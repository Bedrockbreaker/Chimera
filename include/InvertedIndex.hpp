#pragma once

#include <cstdint>
#include <vector>

struct InvertedIndex
{
private:
	struct Node
	{
		int32_t parentIndex = -1;

		int32_t firstChildIndex = -1;

		int32_t nextSiblingIndex = -1;

		int32_t data = -1;
	};

	std::vector<Node> Nodes;

public:
	void AddNode(int32_t parentIndex, int32_t data);

	inline int32_t GetParentIndex(int32_t index) const { return Nodes[index].parentIndex; }

	inline int32_t GetFirstChildIndex(int32_t index) const { return Nodes[index].firstChildIndex; }

	inline int32_t GetNextSiblingIndex(int32_t index) const { return Nodes[index].nextSiblingIndex; }

	inline int32_t GetData(int32_t index) const { return Nodes[index].data; }
};
