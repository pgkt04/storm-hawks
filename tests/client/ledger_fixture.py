"""Synthetic single-node shirts for host-side ledger and delivery edge cases.

Real InventoryItem sockets, ShopMode stock and phrase codes run only in the
isolated client. No game source or bytecode is loaded by host unit tests.
"""
from types import SimpleNamespace


class Shirt:
    def insert(self, node, socket):
        assert socket == 1
        self.prototype = node['prototype_id']
        self.condition = node['condition']
        self.colours = node['colour1'], node['colour2']

    def cost(self):
        return ITEMS[self.prototype]['cost']

    def serialize(self, slot, socket):
        return [dict(prototype_id=self.prototype, condition=self.condition,
                     colour1=self.colours[0], colour2=self.colours[1],
                     inventoryLocation=slot, socketCode=socket)]


def deserialize(nodes):
    result = {}
    for node in nodes:
        item = Shirt()
        item.insert(node, node['socketCode'])
        result[node['inventoryLocation']] = item
    return result


def swap(mapping, source, target):
    moved = mapping.pop(source)
    if target in mapping:
        mapping[source] = mapping[target]
    mapping[target] = moved


ITEMS = {62: {'cost': 1960, 'clothes_setting': 1}, 38: {'cost': 1080, 'clothes_setting': 2}}
MODULES = {
    'InventoryItem': SimpleNamespace(WEAR_SLOT_COUNT=16, TOTAL_SLOT_COUNT=256, InventoryItem=Shirt,
                                     serialize=lambda gear: [v.serialize(k, 1)[0] for k, v in gear.items()],
                                     deserialize=deserialize, swapInventorySlots=swap),
    'items': SimpleNamespace(ITEM_MAP=ITEMS, CLOTHES_DESC={}),
}
