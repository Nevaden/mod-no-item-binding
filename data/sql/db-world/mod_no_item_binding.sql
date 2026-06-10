-- mod-no-item-binding
-- Removes Bind on Pickup (1) and Bind on Equip (2) from all item templates.
-- Bind on Use (3) and Quest items (4) are intentionally left unchanged.
UPDATE `item_template` SET `bonding` = 0 WHERE `bonding` IN (1, 2);
