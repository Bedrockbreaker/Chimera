#pragma once

#include <cstdint>
#include <iterator>
#include <linux/input.h>

/// A ring buffer of key up/down events
template <uint8_t size>
class KeyRingBuffer
{
public:
	struct Entry;

private:
	/// The internal ring buffer
	std::array<Entry, size> ringBuffer {};

	/// The oldest entry in the ring buffer
	uint8_t head = 0;

	/// The newest entry in the ring buffer
	uint8_t tail = 0;

public:
	/// An entry in the ring buffer
	struct Entry : public input_event
	{
	public:
		/// The device index in the owning InputProcessor
		int32_t deviceIndex;

		Entry() = default;

		Entry(input_event event, int32_t deviceIndex) : input_event(event), deviceIndex(deviceIndex) {}
	};

	/// An iterator over the ring buffer. Always runs tail -> head (newest -> oldest)
	struct Iterator
	{
	private:
		/// The ring buffer
		Entry* ringBuffer;

		/// The total size of the ring buffer
		uint8_t bufferSize;

		/// The current offset in the ring buffer
		uint8_t offset;

		/// The newest entry in the ring buffer
		uint8_t tail;

	public:
		using iterator_category = std::forward_iterator_tag;

		using difference_type = std::ptrdiff_t;

		using value_type = Entry;

		using pointer = Entry*;

		using reference = Entry&;

		Iterator() = default;

		Iterator(const Iterator& other)
			: ringBuffer(other.ringBuffer),
			  bufferSize(other.bufferSize),
			  offset(other.offset),
			  tail(other.tail)
		{
		}

		Iterator& operator=(const Iterator& other)
		{
			ringBuffer = other.ringBuffer;
			bufferSize = other.bufferSize;
			offset = other.offset;
			tail = other.tail;
			return *this;
		}

		Entry& operator*() const { return ringBuffer[(tail - offset + bufferSize) % bufferSize]; }

		Entry* operator->() const { return &**this; }

		Iterator& operator++()
		{
			--offset;
			return *this;
		}

		Iterator operator++(int)
		{
			Iterator temp = *this;
			--(*this);
			return temp;
		}

		friend bool operator==(const Iterator& lhs, const Iterator& rhs) { return lhs.offset == rhs.offset; }

		friend bool operator!=(const Iterator& lhs, const Iterator& rhs) { return !(lhs == rhs); }

	private:
		explicit Iterator(Entry* ringBuffer, uint8_t bufferSize, uint8_t tail)
			: ringBuffer(ringBuffer),
			  bufferSize(bufferSize),
			  offset(tail),
			  tail(tail)
		{
		}

		friend class KeyRingBuffer;
	};

	/// Get an iterator starting at the newest entry
	Iterator begin() const { return Iterator { ringBuffer.data(), size, tail }; }

	/// Get an iterator starting at the oldest entry
	Iterator end() const { return Iterator { ringBuffer.data(), size, head }; }

	/// Push an entry onto the ring buffer
	void PushBack(Entry&& entry);

private:
	static_assert(std::forward_iterator<Iterator>);
};
