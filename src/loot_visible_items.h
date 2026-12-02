#ifndef FALLOUT_LOOT_VISIBLE_ITEMS_H_
#define FALLOUT_LOOT_VISIBLE_ITEMS_H_

#include <vector>

namespace fallout {

// Where a row in the touch loot/steal list came from.
enum class LootVisibleKind {
    // In the owner's inventory, the list the classic loot window draws.
    Inventory,
    // Taken out of that inventory while stealing (a hand or worn armor).
    Equipped,
    // A pickable item on the target's tile. The classic window does not list
    // it; on a computer it is clicked on the ground.
    Ground,
};

template <typename Item>
struct LootVisibleItem {
    Item* item;
    LootVisibleKind kind;
    // 0 left hand, 1 right hand, 2 armor. Meaningful for `Equipped`.
    int slot;
};

template <typename Item>
struct LootVisibleSource {
    Item* const* inventory;
    int inventoryCount;
    Item* leftHand;
    Item* rightHand;
    Item* armor;
    Item* const* ground;
    int groundCount;
};

// Rows the single-screen loot/steal list shows.
//
// Equipped gear is first: stealing removes it from the inventory, and the
// classic window only draws some of it, for a party member, on the wide
// layout. Inventory follows, in the caller's order (newest first, as the
// classic list). Ground items are last. The same object is listed once;
// inventory wins over the ground, and a two-handed weapon (one object in
// both hands) is one row.
template <typename Item>
std::vector<LootVisibleItem<Item>> lootVisibleItems(const LootVisibleSource<Item>& source)
{
    std::vector<LootVisibleItem<Item>> items;

    auto append = [&](Item* item, LootVisibleKind kind, int slot) {
        if (item == nullptr) {
            return;
        }
        for (const LootVisibleItem<Item>& entry : items) {
            if (entry.item == item) {
                return;
            }
        }
        items.push_back({ item, kind, slot });
    };

    append(source.leftHand, LootVisibleKind::Equipped, 0);
    append(source.rightHand, LootVisibleKind::Equipped, 1);
    append(source.armor, LootVisibleKind::Equipped, 2);
    for (int index = 0; index < source.inventoryCount; index++) {
        append(source.inventory[index], LootVisibleKind::Inventory, -1);
    }
    for (int index = 0; index < source.groundCount; index++) {
        append(source.ground[index], LootVisibleKind::Ground, -1);
    }
    return items;
}

} // namespace fallout

#endif /* FALLOUT_LOOT_VISIBLE_ITEMS_H_ */
