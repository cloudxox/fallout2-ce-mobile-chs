// The touch loot list must include every item the classic loot window can
// show or take: the inventory, gear stealing has removed from it, and
// pickable items on the target's tile. A two-handed weapon is one row.

#include <stdio.h>
#include <stdlib.h>

#include <vector>

#include "loot_visible_items.h"

#define CHECK(condition)                                                  \
    do {                                                                  \
        if (!(condition)) {                                               \
            fprintf(stderr, "FAIL: line %d: %s\n", __LINE__, #condition); \
            exit(EXIT_FAILURE);                                           \
        }                                                                 \
    } while (false)

namespace {

struct Item {
    int id;
};

using Row = fallout::LootVisibleItem<Item>;

std::vector<Row> list(fallout::LootVisibleSource<Item> source)
{
    return fallout::lootVisibleItems(source);
}

} // namespace

int main()
{
    Item pack { 1 };
    Item ammo { 2 };
    Item knife { 3 };
    Item rifle { 4 };
    Item armor { 5 };
    Item caps { 6 };

    Item* inventory[] = { &pack, &ammo };
    fallout::LootVisibleSource<Item> inventoryOnly { inventory, 2, nullptr, nullptr, nullptr, nullptr, 0 };
    std::vector<Row> rows = list(inventoryOnly);
    CHECK(rows.size() == 2);
    CHECK(rows[0].item == &pack && rows[0].kind == fallout::LootVisibleKind::Inventory);
    CHECK(rows[1].item == &ammo && rows[1].kind == fallout::LootVisibleKind::Inventory);

    // Stealing: both hands and the armor are off the inventory list.
    // The rifle is one object in both hands.
    fallout::LootVisibleSource<Item> stolen { inventory, 2, &rifle, &rifle, &armor, nullptr, 0 };
    rows = list(stolen);
    CHECK(rows.size() == 4);
    CHECK(rows[0].item == &rifle && rows[0].kind == fallout::LootVisibleKind::Equipped && rows[0].slot == 0);
    CHECK(rows[1].item == &armor && rows[1].kind == fallout::LootVisibleKind::Equipped && rows[1].slot == 2);
    CHECK(rows[2].item == &pack);
    CHECK(rows[3].item == &ammo);

    // Different hands stay separate. A left-hand knife the wide party
    // slots never draw is still a row.
    fallout::LootVisibleSource<Item> hands { nullptr, 0, &knife, &rifle, nullptr, nullptr, 0 };
    rows = list(hands);
    CHECK(rows.size() == 2);
    CHECK(rows[0].item == &knife && rows[0].slot == 0);
    CHECK(rows[1].item == &rifle && rows[1].slot == 1);

    // Caps on the corpse's tile, and a second pointer at the pack that is
    // already in the inventory: the pack stays an inventory row.
    Item* ground[] = { &caps, &pack };
    fallout::LootVisibleSource<Item> tile { inventory, 2, nullptr, nullptr, nullptr, ground, 2 };
    rows = list(tile);
    CHECK(rows.size() == 3);
    CHECK(rows[0].item == &pack && rows[0].kind == fallout::LootVisibleKind::Inventory);
    CHECK(rows[1].item == &ammo && rows[1].kind == fallout::LootVisibleKind::Inventory);
    CHECK(rows[2].item == &caps && rows[2].kind == fallout::LootVisibleKind::Ground);

    fallout::LootVisibleSource<Item> empty { nullptr, 0, nullptr, nullptr, nullptr, nullptr, 0 };
    CHECK(list(empty).empty());

    printf("ok\n");
    return EXIT_SUCCESS;
}
