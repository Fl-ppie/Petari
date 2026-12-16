#pragma once

#include "Game/Util/JMapInfo.hpp"

class PatchHandler {
public:
    PatchHandler();

    void init();

    // Domes
    const char* getNewGalaxy(const char*);
    s32 getGalaxyType(const char*);
    s32 getGalaxyUnlock(const char*);
    f32 getGalaxyOrbitRadius(const char*);
    f32 getGalaxyAngle(const char*);
    u32 getReturnDome(const char*);

    // Lumas
    const char* getNewLumaGalaxy(const char*);
    const char* getPinkLumaGalaxy(s32);
    const char* getGreenLumaGalaxy(s32);
    s32 getStarPieceNum(s32);

    // Gateway
    const char* getGatewayGalaxy();

    // Network
    u32 getAddress();
    u32 getPort();

    // Dome shuffle
    s32 getDomeIndex(s32);

    // Mario colours
    const char* getColour(const char*);

    // Powerstar colours
    s32 getColourFrame(const char*, s32);

    // Options
    s32 getGalaxyVisibility();
    s32 getColourVisibility();

    /* 0x00 */ JMapInfo* mDomeInfo;
    /* 0x04 */ JMapInfo* mNetworkInfo;
    /* 0x08 */ JMapInfo* mLumaInfo;
    /* 0x0C */ JMapInfo* mGatewayInfo;
    /* 0x10 */ JMapInfo* mDomeShuffleInfo;
    /* 0x14 */ JMapInfo* mMarioColoursInfo;
    /* 0x18 */ JMapInfo* mPowerStarColoursInfo;
    /* 0x1C */ JMapInfo* mOptionsInfo;
};
