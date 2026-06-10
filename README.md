# mod-no-item-binding

Removes Bind on Pickup (BoP) and Bind on Equip (BoE) from all items on an AzerothCore WotLK 3.3.5a server. Intended for private/friends-only servers where gear sharing is desired.

Bind on Use (3) and Quest items (4) are intentionally left unchanged.

---

## How it works

- **SQL**: Sets `bonding = 0` on all BoP/BoE entries in `item_template` so items never bind in the first place.
- **C++ hooks**: A `PlayerScript` watches every path an item can enter a player's inventory (loot, crafting, quest rewards, group rolls, equip) and clears the soulbound flag as a safety net for any edge case.

---

## Installation

### 1. Copy the module

Place this folder into your AzerothCore `modules/` directory:

```
azerothcore-wotlk/
└── modules/
    └── mod-no-item-binding/   ← this folder
```

### 2. Apply the SQL

Apply the world database SQL to clear binding from all item templates:

```bash
mysql -u acore -p acore_world < data/sql/db-world/mod_no_item_binding.sql
```

If you have existing characters with already-bound items in their bags, also run this against the characters database to clear those:

```sql
UPDATE item_instance SET flags = flags & ~1 WHERE flags & 1;
```

```bash
mysql -u acore -p acore_characters -e "UPDATE item_instance SET flags = flags & ~1 WHERE flags & 1;"
```

### 3. Copy the config

Copy `conf/mod_no_item_binding.conf.dist` to your server's `configs/modules/` folder and rename it (remove `.dist`):

```
bin/configs/modules/mod_no_item_binding.conf
```

The module is **enabled by default**. To disable without removing the module, set `NoItemBinding.Enable = 0` in the conf file.

### 4. Rebuild

Run `Rebuild-Server.bat` from your AzerothCore build directory. CMake auto-discovers the module — no changes to any CMakeLists.txt are needed.

### 5. Deploy and restart

Copy the new `worldserver.exe` (or `worldserver` on Linux) to your `bin/` folder and restart the server.

---

## Removing the "Bind on Pickup / Bind on Equip" tooltip text

Even after applying the SQL, players may still see the old binding text on items they have already seen. This is because the WoW client caches item data locally. To clear it:

1. Close the WoW client.
2. Navigate to your client's cache folder:
   ```
   <WoW Client>/Cache/WDB/<locale>/
   ```
   (e.g. `Cache/WDB/enUS/`)
3. Delete `itemcache.wdb`.
4. Relaunch the client.

The client will re-fetch item data from the server and the binding text will no longer appear.

---

## Configuration

| Option | Default | Description |
|--------|---------|-------------|
| `NoItemBinding.Enable` | `1` | Set to `0` to disable the module without removing it. |

---

## Compatibility

- AzerothCore WotLK 3.3.5a
- Tested with [trickerer's AzerothCore-wotlk-with-NPCBots fork](https://github.com/trickerer/AzerothCore-wotlk-with-NPCBots)
