#include "Inagaki/GameAudioMain.h"

#include "Inagaki/GameSoundMgr.h"
#include "Inagaki/GameMapSoundMgr.h"
#include "Inagaki/GameMapSoundMgr.h"
#include "Inagaki/GameAudioMgr.h"
#include "JSystem/JAudio/System/JASAudioThread.h"
#include "JSystem/JAudio/System/JASWaveArcLoader.h"
#include "JSystem/JAudio/System/JASWaveBank.h"

namespace GameAudio {

Main *Main::msBasic;
static void *mLastBaaPointer;

Main::Main() {

}

void Main::init(JKRSolidHeap *, u32, void *, void *, u32) {}

void Main::bootDSP() {
    JASAudioThread::bootDSP();
}

bool Main::isActive() {
    return mState.raw & 0x10;
}

void Main::initRaceSound() {
    if(_70){
        _70->stop(0);
    }

    mState.flags.b2 = false;
    mState.flags.b4 = false;

    CharacterSoundMgr::initAll();
    KartSoundMgr::initAll();
    ObjectSoundMgr::initAll();
    RockSoundMgr::initAll();
    NpcCarSoundMgr::initAll();
    ShoreSoundMgr::initAll();
    CoasterSoundMgr::initAll();
    MapSoundObjectMgr::initAll();
    CircleSoundMgr::initAll();

    u8 parameters = Parameters::getPlayerMode();

    switch(parameters)
    {
        case 0:
            setRaceSeVolume(GA_PLAY_SE_VOLUME_1P, 0);
            break;

        case 1:
            setRaceSeVolume(GA_PLAY_SE_VOLUME_2P, 0);
            break;

        case 2:
            setRaceSeVolume(GA_PLAY_SE_VOLUME_3P, 0);
            break;

        case 3:
            setRaceSeVolume(GA_PLAY_SE_VOLUME_4P, 0);
            break;
    }

    _a0 = 1.f;
    updateBgmVolume(0);
}

void Main::frameWork() {
    checkResetInner();
    checkBgm();
    CharacterSoundMgr::frameWorkAll();
    KartSoundMgr::frameWorkAll();
    ObjectSoundMgr::frameWorkAll();
    RockSoundMgr::frameWorkAll();
    NpcCarSoundMgr::frameWorkAll();
    ShoreSoundMgr::frameWorkAll();
    checkThunderMode();
    checkCourceOnRace();
    checkSection();

    JAUSoundMgr* mgr = mMgr;

    mgr->calc();
    mgr->mixOut();
    _80++;
}

void Main::changeSection(u32) {}

void Main::checkSection() {}

bool Main::isWaveLoaded(WS_ID id) {
    JAUSectionHeap* sectionHeap = JASGlobalInstance<JAUSectionHeap>::sInstance;
    if(sectionHeap != nullptr)
    {
        JASWaveBank* bank = sectionHeap->sectionHeapData_.waveBankTable.getWaveBank(id);

        if(bank != nullptr)
        {
            JASWaveArc* arc = bank->getWaveArc(0);
            if (arc->_4c == 2) {
                return true;
            }
        }
    }

    return false;
}

void Main::checkCourceOnRace() {}

void Main::setPause(PAUSE_STATUS) {}

void Main::startSequenceBgm(u32) {}

void Main::stopSequenceBgm(u32) {}

u32 Main::getPlayingSequenceID() {}

void Main::prepareStreamBgm(u32) {}

void Main::startStreamBgm(u32) {}

void Main::stopStreamBgm(u32) {}

u32 Main::getPlayingStreamID() {}

void Main::setInvincibleBgm(u8, u8) {}

void Main::clearInvincibleBgm(u8, u8) {}

void Main::startInvincibleBgm(u8, bool) {}

void Main::checkBgm() {}

void Main::startSystemSe(u32) {}

void Main::stopSystemSe(u32) {}

void Main::startRaceSystemSe(u32) {}

void Main::startKartSystemSe(u8, u32) {}

void Main::checkThunderMode() {}

void Main::setThunderMode(u8) {}

void Main::clearThunderMode(u8) {}

void Main::startBombPointSe(u8, u8) {}

void Main::startBombReachSe(u8, u8) {}

void Main::setMasterVolume(s8) {}

f32 Main::getMasterVolumeValue() {}

void Main::setBgmVolume(f32) {}

void Main::updateBgmVolume(u32) {}

void Main::fadeOutAll(u32) {}

void Main::setRaceSeVolume(f32, u32) {}

void Main::setOutputMode(u32) {}

void Main::resetAudio(u32) {}

void Main::resumeAudio() {}

void Main::checkResetInner() {}

void Main::setGoalProcess() {}

void Main::processSeqCallback(JASTrack *, u16) {}


}
