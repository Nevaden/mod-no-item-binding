#include "ScriptMgr.h"
#include "Player.h"
#include "Item.h"
#include "Config.h"
#include "Group.h"

class NoItemBindingScript : public PlayerScript
{
public:
    NoItemBindingScript() : PlayerScript("NoItemBindingScript") {}

    // Creature/object loot
    void OnPlayerLootItem(Player* /*player*/, Item* item, uint32 /*count*/, ObjectGuid /*lootguid*/) override
    {
        Unbind(item);
    }

    // Any new item stored in bags (catch-all: covers most paths)
    void OnPlayerStoreNewItem(Player* /*player*/, Item* item, uint32 /*count*/) override
    {
        Unbind(item);
    }

    // Crafted items
    void OnPlayerCreateItem(Player* /*player*/, Item* item, uint32 /*count*/) override
    {
        Unbind(item);
    }

    // Quest reward items
    void OnPlayerQuestRewardItem(Player* /*player*/, Item* item, uint32 /*count*/) override
    {
        Unbind(item);
    }

    // Group roll (Need/Greed) wins
    void OnPlayerGroupRollRewardItem(Player* /*player*/, Item* item, uint32 /*count*/, RollVote /*voteType*/, Roll* /*roll*/) override
    {
        Unbind(item);
    }

    // Equip — catches BoE items that bind on equip
    void OnPlayerEquip(Player* /*player*/, Item* item, uint8 /*bag*/, uint8 /*slot*/, bool /*update*/) override
    {
        Unbind(item);
    }

private:
    static void Unbind(Item* item)
    {
        if (!sConfigMgr->GetOption<bool>("NoItemBinding.Enable", true))
            return;
        if (item && item->IsSoulBound())
            item->SetBinding(false);
    }
};

void AddSC_NoItemBinding()
{
    new NoItemBindingScript();
}
