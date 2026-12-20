#include "Core/IPC.hpp"

#include <dbus-cxx.h>
#include <mutex>
#include <spawn.h>
#include <sys/wait.h>

#include "Core/Program.hpp"

void IPC::StartServer()
{
	if (Connection->request_name("bedrock.chimera", DBUSCXX_NAME_FLAG_REPLACE_EXISTING)
		!= DBus::RequestNameResponse::PrimaryOwner)
		QuitImmediate(5, "Failed to create DBus server.");

	Runner.Initialize();

	Program::Instance.AddThreadToWait(std::thread(&IPC::ReapChildren, this));
}

std::vector<char*> IPC::GetArgs(const std::string& arg0, const std::vector<std::string>& args)
{
	std::vector<char*> result;
	result.reserve(args.size() + 2);

	result.push_back(const_cast<char*>(arg0.data()));

	for (const std::string& arg : args)
		result.push_back(const_cast<char*>(arg.data()));

	result.push_back(nullptr);

	return result;
}

template <bool bUsePath>
std::future<int32_t> IPC::LaunchProcess_Internal(const std::string& program, const std::vector<std::string>& args)
{
	std::unique_lock creationLock { ChildCreationMutex };

	int32_t pid = fork();

	switch (pid)
	{
		case -1:
			std::println(std::cerr, "Failed to launch {}", program);
			return {};
		case 0:
			if constexpr (bUsePath)
				execvp(program.data(), GetArgs(program, args).data());
			else
				execv(program.data(), GetArgs(program, args).data());

			_exit(127);
		default:
			std::unique_lock lock { PendingChildrenMutex };

			std::pair<std::unordered_map<int32_t, std::promise<int32_t>>::iterator, bool> insertion =
				PendingChildren.emplace(pid, std::promise<int32_t> {});

			ReaperNotifier.notify_one();
			return insertion.first->second.get_future();
	}
}

template std::future<int32_t>
	IPC::LaunchProcess_Internal<true>(const std::string& program, const std::vector<std::string>& args);

template std::future<int32_t>
	IPC::LaunchProcess_Internal<false>(const std::string& program, const std::vector<std::string>& args);

void IPC::ReapChildren()
{
	Program::Instance.AddOnQuitListener([this]() {
		{
			std::unique_lock lock { PendingChildrenMutex };

			for (const std::pair<const int32_t, std::promise<int32_t>>& pair : PendingChildren)
				while (kill(pair.first, SIGKILL) != 0)
					if (errno != EINTR) break;
		}

		ReaperNotifier.notify_one();
	});

	while (Program::Instance.IsRunning())
	{
		int32_t exitStatus;
		int32_t pid = waitpid(-1, &exitStatus, 0);

		if (pid < 0)
		{
			int32_t errorCode = errno;

			if (errorCode == EINTR) continue;

			if (errorCode == ECHILD)
			{
				std::unique_lock lock { PendingChildrenMutex };

				ReaperNotifier.wait(
					lock, [this]() { return !this->PendingChildren.empty() || !Program::Instance.IsRunning(); });

				if (!Program::Instance.IsRunning()) break;

				continue;
			}

			QuitImmediate(10, "waitpid encountered unknown error: " + std::to_string(errno));
		}

		std::unique_lock creationLock { ChildCreationMutex };
		std::unique_lock lock { PendingChildrenMutex };

		std::unordered_map<int32_t, std::promise<int32_t>>::iterator it = PendingChildren.find(pid);
		if (it == PendingChildren.end()) continue;

		int32_t exitCode = -1;

		if (WIFEXITED(exitStatus))
			exitCode = WEXITSTATUS(exitStatus);
		else if (WIFSIGNALED(exitStatus))
			exitCode = 128 + WTERMSIG(exitStatus);

		it->second.set_value(exitCode);
		PendingChildren.erase(it);
	}
}
