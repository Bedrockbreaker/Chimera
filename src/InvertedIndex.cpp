#include "InvertedIndex.hpp"

void InvertedIndex::AddNode(int32_t parentIndex, int32_t data)
{
	Nodes.push_back({ parentIndex, -1, -1, data });

	int32_t newIndex = Nodes.size() - 1;

	if (parentIndex != -1)
	{
		if (Nodes[parentIndex].firstChildIndex == -1) Nodes[parentIndex].firstChildIndex = newIndex;

		int32_t siblingIndex = Nodes[parentIndex].firstChildIndex;
		if (siblingIndex != newIndex)
		{
			while (Nodes[siblingIndex].nextSiblingIndex != -1)
				siblingIndex = Nodes[siblingIndex].nextSiblingIndex;

			Nodes[siblingIndex].nextSiblingIndex = newIndex;
		}
	}
}
