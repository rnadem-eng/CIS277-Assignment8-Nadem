#include "RoomDispatch.h"

#include <cstddef>
#include <utility>

using namespace std;

namespace
{
    bool higherPriority(const RoomLoad &first,
                        const RoomLoad &second)
    {
        if (first.openRequests != second.openRequests)
        {
            return first.openRequests > second.openRequests;
        }

        if (first.room.location != second.room.location)
        {
            return first.room.location < second.room.location;
        }

        return first.room.id < second.room.id;
    }

    void siftDown(vector<RoomLoad> &heap, size_t parent)
    {
        while (parent < heap.size() / 2)
        {
            size_t left = 2 * parent + 1;
            size_t right = left + 1;
            size_t bestChild = left;

            if (right < heap.size() &&
                higherPriority(heap[right], heap[left]))
            {
                bestChild = right;
            }

            if (!higherPriority(heap[bestChild], heap[parent]))
            {
                break;
            }

            swap(heap[parent], heap[bestChild]);
            parent = bestChild;
        }
    }
}

void buildRoomHeap(vector<RoomLoad> &rooms)
{
    for (size_t parent = rooms.size() / 2; parent > 0;)
    {
        parent--;
        siftDown(rooms, parent);
    }
}

optional<RoomLoad> takeBusiest(vector<RoomLoad> &heap)
{
    if (heap.empty())
    {
        return nullopt;
    }

    RoomLoad busiest = std::move(heap.front());

    if (heap.size() == 1)
    {
        heap.pop_back();
        return busiest;
    }

    heap.front() = std::move(heap.back());
    heap.pop_back();

    siftDown(heap, 0);

    return busiest;
}