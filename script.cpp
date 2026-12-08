#include "inc/natives.h"
#include "inc/types.h"
#include "inc/main.h"
#include "script.h"
#include <vector>

const std::vector<Hash> REVOLVER_HASHES = {
    0x169F59F7, // WEAPON_REVOLVER_CATTLEMAN
    0xC9622757, // WEAPON_REVOLVER_CATTLEMAN_JOHN
    0x16D655F7, // WEAPON_REVOLVER_CATTLEMAN_MEXICAN
    0xF5E4207F, // WEAPON_REVOLVER_CATTLEMAN_PIG
    0x0797FBF5, // WEAPON_REVOLVER_DOUBLEACTION
    0x23C706CD, // WEAPON_REVOLVER_DOUBLEACTION_EXOTIC
    0x83DD5617, // WEAPON_REVOLVER_DOUBLEACTION_GAMBLER
    0x7BBD1FF6, // WEAPON_REVOLVER_SCHOFIELD
    0x0247E783, // WEAPON_REVOLVER_SCHOFIELD_CALLOWAY
    0xE195D259, // WEAPON_REVOLVER_SCHOFIELD_GOLDEN
    0x5B2D26B5, // WEAPON_REVOLVER_LEMAT
    0x07E945C8, // WEAPON_REVOLVER_NAVY
    0x24E25285  // WEAPON_REVOLVER_NAVY_CROSSOVER
};

bool IsRevolver(Hash weaponHash) {
    for (Hash h : REVOLVER_HASHES) {
        if (weaponHash == h) return true;
    }
    return false;
}

void UpdateRevolvers() {
    Ped playerPed = PLAYER::PLAYER_PED_ID();
    if (!ENTITY::DOES_ENTITY_EXIST(playerPed) || ENTITY::IS_ENTITY_DEAD(playerPed)) return;

    Hash mainWep = 0, offhandWep = 0;
    WEAPON::GET_CURRENT_PED_WEAPON(playerPed, &mainWep, true, 0, false);
    WEAPON::GET_CURRENT_PED_WEAPON(playerPed, &offhandWep, true, 1, false);

    bool mainIsRev = IsRevolver(mainWep);
    bool offIsRev = IsRevolver(offhandWep);

    // 1. 2-shot chest kill at ANY distance (3.8x overcomes long-range dropoff)
    if (mainIsRev || offIsRev) {
        PLAYER::SET_PLAYER_WEAPON_DAMAGE_MODIFIER(PLAYER::PLAYER_ID(), 3.8f);
        // Native hash for _SET_WEAPON_DAMAGE_MODIFIER
        invoke<Void>(0xD04AD186CE8BB129, mainWep, 3.8f);
        if (offIsRev) {
            invoke<Void>(0xD04AD186CE8BB129, offhandWep, 3.8f);
        }
    } else {
        PLAYER::SET_PLAYER_WEAPON_DAMAGE_MODIFIER(PLAYER::PLAYER_ID(), 1.0f);
    }

    // 2. Dual-wield reload = 0.5s per bullet in ONE cylinder (e.g. 9-shot LeMat = 4.5s)
    if (PED::IS_PED_RELOADING(playerPed) && mainIsRev && offIsRev) {
        int clipSize = WEAPON::GET_MAX_AMMO_IN_CLIP(playerPed, mainWep, true);
        if (clipSize <= 0) clipSize = 6;

        float targetSeconds = clipSize * 0.5f;
        float vanillaSeconds = clipSize * 1.65f;
        float speedMult = vanillaSeconds / targetSeconds;

        // Native hash for SET_ENTITY_ANIM_SPEED
        invoke<Void>(0x11CDABDC7783B2BC, playerPed, "mech_weapons_dual@generic@reload", "reload_loop", speedMult);
        invoke<Void>(0x11CDABDC7783B2BC, playerPed, "mech_weapons_dual@revolver@lemat@reload", "reload_loop", speedMult);
    }
}

void ScriptMain() {
    while (true) {
        UpdateRevolvers();
        WAIT(0);
    }
}
