#include "Archipelago/PatchHandler.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <cstdio>

namespace {
    const char* sPatchFile = "Patch.arc";
};

PatchHandler::PatchHandler()
    : mDomeInfo(), mNetworkInfo(), mLumaInfo(), mGatewayInfo(), mDomeShuffleInfo(), mMarioColoursInfo(), mPowerStarColoursInfo(), mOptionsInfo() {
    mDomeInfo = new JMapInfo();
    mNetworkInfo = new JMapInfo();
    mLumaInfo = new JMapInfo();
    mGatewayInfo = new JMapInfo();
    mDomeShuffleInfo = new JMapInfo();
    mMarioColoursInfo = new JMapInfo();
    mPowerStarColoursInfo = new JMapInfo();
    mOptionsInfo = new JMapInfo();
}

void PatchHandler::init() {
    mDomeInfo->attach(MR::loadResourceFromArc(::sPatchFile, "Domes.bcsv"));
    mNetworkInfo->attach(MR::loadResourceFromArc(::sPatchFile, "Network.bcsv"));
    mLumaInfo->attach(MR::loadResourceFromArc(::sPatchFile, "Lumas.bcsv"));
    mGatewayInfo->attach(MR::loadResourceFromArc(::sPatchFile, "Gateway.bcsv"));
    mDomeShuffleInfo->attach(MR::loadResourceFromArc(::sPatchFile, "DomeShuffle.bcsv"));
    mMarioColoursInfo->attach(MR::loadResourceFromArc(::sPatchFile, "MarioColours.bcsv"));
    mPowerStarColoursInfo->attach(MR::loadResourceFromArc(::sPatchFile, "StarColours.bcsv"));
    mOptionsInfo->attach(MR::loadResourceFromArc(::sPatchFile, "Options.bcsv"));
}

const char* PatchHandler::getNewGalaxy(const char* pGalaxyName) {
    JMapInfoIter iter = mDomeInfo->findElement("name", pGalaxyName, 0);

    const char* pNewName = nullptr;
    if (iter.getValue("new_name", &pNewName)) {
        return pNewName;
    }

    return nullptr;
}

s32 PatchHandler::getGalaxyType(const char* pGalaxyName) {
    JMapInfoIter iter = mDomeInfo->findElement("name", pGalaxyName, 0);

    s32 type = -1;
    if (iter.getValue("type", &type)) {
        return type;
    }

    return -1;
}

s32 PatchHandler::getGalaxyUnlock(const char* pGalaxyName) {
    JMapInfoIter iter = mDomeInfo->findElement("name", pGalaxyName, 0);

    s32 unlock = -1;
    if (iter.getValue("unlock", &unlock)) {
        return unlock;
    }

    return -1;
}

f32 PatchHandler::getGalaxyOrbitRadius(const char* pGalaxyName) {
    JMapInfoIter iter = mDomeInfo->findElement("name", pGalaxyName, 0);

    f32 radius = 0.0f;
    if (iter.getValue("radius", &radius)) {
        return radius;
    }

    return 0.0f;
}

f32 PatchHandler::getGalaxyAngle(const char* pGalaxyName) {
    JMapInfoIter iter = mDomeInfo->findElement("name", pGalaxyName, 0);

    f32 angle = 0.0f;
    if (iter.getValue("angle", &angle)) {
        return angle;
    }

    return 0.0f;
}

u32 PatchHandler::getReturnDome(const char* pNewGalaxyName) {
    JMapInfoIter iter = mDomeInfo->findElement("new_name", pNewGalaxyName, 0);

    s32 returnDome = 0;
    if (iter.getValue("dome", &returnDome)) {
        return returnDome;
    }

    return 0;
}

const char* PatchHandler::getNewLumaGalaxy(const char* pOldGalaxyName) {
    JMapInfoIter iter = mLumaInfo->findElement("name", pOldGalaxyName, 0);

    const char* pNewName = nullptr;
    if (iter.getValue("new_name", &pNewName)) {
        return pNewName;
    }

    return nullptr;
}

const char* PatchHandler::getPinkLumaGalaxy(s32 idx) {
    JMapInfoIter iter = mLumaInfo->findElement("pink_index", idx, 0);

    const char* pNewName = nullptr;
    if (iter.getValue("new_name", &pNewName)) {
        return pNewName;
    }

    return nullptr;
}

const char* PatchHandler::getGreenLumaGalaxy(s32 idx) {
    JMapInfoIter iter = mLumaInfo->findElement("green_index", idx, 0);

    const char* pNewName = nullptr;
    if (iter.getValue("new_name", &pNewName)) {
        return pNewName;
    }

    return nullptr;
}

s32 PatchHandler::getStarPieceNum(s32 idx) {
    JMapInfoIter iter = mLumaInfo->findElement("pink_index", idx, 0);

    s32 num = 0;
    if (iter.getValue("requirement", &num)) {
        return num;
    }

    return 0;
}

const char* PatchHandler::getGatewayGalaxy() {
    JMapInfoIter iter = mGatewayInfo->findElement("name", "HeavensDoorGalaxy", 0);

    const char* pGatewayGalaxy = nullptr;
    if (iter.getValue("new_name", &pGatewayGalaxy)) {
        return pGatewayGalaxy;
    }

    return nullptr;
}

u32 PatchHandler::getAddress() {
    u32 address = 0;
    if (mNetworkInfo->getValue(0, "address", &address)) {
        return address;
    }

    return 0;
}

u32 PatchHandler::getPort() {
    u32 port = 0;
    if (mNetworkInfo->getValue(0, "port", &port)) {
        return port;
    }

    return 0;
}

s32 PatchHandler::getDomeIndex(s32 idx) {
    JMapInfoIter iter = mDomeShuffleInfo->findElement("old_index", idx, 0);

    s32 index = 0;
    if (iter.getValue("new_index", &index)) {
        return index;
    }

    return -1;
}

const char* PatchHandler::getColour(const char* pPartName) {
    JMapInfoIter iter = mMarioColoursInfo->findElement("body_part", pPartName, 0);

    const char* pColour = nullptr;
    if (iter.getValue("colour", &pColour)) {
        return pColour;
    }

    return nullptr;
}

s32 PatchHandler::getColourFrame(const char* pStageName, s32 idx) {
    JMapInfoIter iter = mPowerStarColoursInfo->findElement("stage_name", pStageName, 0);

    char buf[16];
    snprintf(buf, sizeof(buf), "scenario_%d", idx);

    s32 frame = -1;
    if (iter.getValue(buf, &frame)) {
        return frame;
    }

    return -1;
}

s32 PatchHandler::getGalaxyVisibility() {
    JMapInfoIter iter = mOptionsInfo->findElement("name", "hide_galaxy", 0);

    s32 visibility = -1;
    if (iter.getValue("value", &visibility)) {
        return visibility;
    }

    return -1;
}

s32 PatchHandler::getColourVisibility() {
    JMapInfoIter iter = mOptionsInfo->findElement("name", "star_colours", 0);

    s32 visibility = -1;
    if (iter.getValue("value", &visibility)) {
        return visibility;
    }

    return -1;
}
