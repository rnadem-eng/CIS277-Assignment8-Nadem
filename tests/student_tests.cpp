#include "RoomDispatch.h"

#include <cassert>
#include <iostream>

using namespace std;

bool hasHigherPriority(const RoomLoad &first,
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

void checkHeap(const vector<RoomLoad> &heap)
{
    for (size_t child = 1; child < heap.size(); child++)
    {
        size_t parent = (child - 1) / 2;

        assert(!hasHigherPriority(heap[child], heap[parent]));
    }
}

int main()
{
    vector<RoomLoad> rooms = {
        {{31, "Library"}, 5},
        {{0, ""}, 0},
        {{10, "Library"}, 5},
        {{17, "Tutoring"}, 9},
        {{24, "Computer Lab"}, 5}};

    vector<RoomLoad> expected = {
        {{17, "Tutoring"}, 9},
        {{24, "Computer Lab"}, 5},
        {{10, "Library"}, 5},
        {{31, "Library"}, 5},
        {{0, ""}, 0}};

    buildRoomHeap(rooms);

    assert(rooms.size() == expected.size());
    checkHeap(rooms);

    for (size_t i = 0; i < expected.size(); i++)
    {
        optional<RoomLoad> next = takeBusiest(rooms);

        assert(next.has_value());
        assert(next->room.id == expected[i].room.id);
        assert(next->room.location == expected[i].room.location);
        assert(next->openRequests == expected[i].openRequests);

        assert(rooms.size() == expected.size() - i - 1);
        checkHeap(rooms);

        cout << next->room.id << " | "
             << next->room.location << " | "
             << next->openRequests << '\n';
    }

    assert(rooms.empty());
    assert(!takeBusiest(rooms).has_value());

    cout << "PASS: priority ties and complete records\n";
    cout << "PASS: remaining heap after every dispatch\n";
    cout << "PASS: full drain and empty removal\n";

    return 0;
}