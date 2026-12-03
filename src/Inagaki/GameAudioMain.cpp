#include "Inagaki/GameAudioMain.h"

#include "Inagaki/GameAudioAudience.h"
#include "Inagaki/GameSoundMgr.h"
#include "Inagaki/GameMapSoundMgr.h"
#include "Inagaki/GameMapSoundMgr.h"
#include "Inagaki/GameAudioMgr.h"
#include "JSystem/JAudio/Interface/JAISound.h"
#include "JSystem/JAudio/Interface/JAISoundHandles.h"
#include "JSystem/JAudio/JAUAudioArchive.h"
#include "JSystem/JAudio/JAUSectionHeap.h"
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

static bool newSection(JAUSectionHeap* sectionHeap, CustomAudience<4>* audience)
{
    JAUSection* section = sectionHeap->pushNewSection();
    JAUAudioArcLoader loader(section);

    loader.load(audience);
    section->finishBuild();

    mLastBaaPointer = audience;
}

void Main::changeSection(u32 r4) {
    // _a4 = 0;
    // bool same = false;

    // if(mLastBaaPointer != &mAudience[r4])
    // {
    //     same = true;
    // }
    // else {
    //     if(mSectionHeap->getNumSections() != 1)
    //     {
    //         mSectionHeap->popSection();
    //     }
    //     else {
    //         mSectionHeap->pushNewSection();
    //         JAUAudioArcLoader arcLoader(mSectionHeap);

    //         arcLoader.load(mAudience);

    //         mSectionHeap->finishBuild();

    //         mLastBaaPointer = mAudience;
    //         same = true;
    //     }
    // }
    // if(same)
    // {
    //     _a4 = &mAudience[r4];
    // }

}

void Main::checkSection() {
    CustomAudience<4>* audience = _a4;
    bool resetAudience;
    if(audience == nullptr)
    {
        return;
    }

    if(GameAudio::mLastBaaPointer == audience)
    {
        resetAudience = true;
    }
    else if(mSectionHeap->getNumSections() != 1 && !mSectionHeap->popSection()){
        resetAudience = false;
    }
    else {
        newSection(mSectionHeap, audience);
        resetAudience = true;
    }

    if(resetAudience) {
        _a4 = nullptr;
    }
}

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

void Main::setPause(PAUSE_STATUS status) {
    if(mPauseStatus == status)
    {
        return;
    }

    if(mPauseStatus != PAUSE_STATUS_PAUSE &&
        (status == PAUSE_STATUS_RESUME || status == PAUSE_STATUS_STOP))
    {
        return;
    }

    mPauseStatus = status;
    switch(status)
    {
        case PAUSE_STATUS_PAUSE:
            _a0 = 0.30708662f;
            SoundMgr<KartSoundMgr>::pauseAll(true);
            SoundMgr<CharacterSoundMgr>::pauseAll(true);
            updateBgmVolume(30);
            break;
        case PAUSE_STATUS_RESUME:
            _a0 = 1.f;
            SoundMgr<KartSoundMgr>::pauseAll(false);
            SoundMgr<CharacterSoundMgr>::pauseAll(false);
            updateBgmVolume(30);
            break;
        case PAUSE_STATUS_STOP:
            SoundMgr<KartSoundMgr>::stopAll();
            SoundMgr<CharacterSoundMgr>::stopAll();
            break;
        default:
            break;
    }
}

void Main::startSequenceBgm(u32) {}

void Main::stopSequenceBgm(u32 fadeout) {
    if(!_6c.isSoundAttached())
    {
        return;
    }
    // Same as in CharacterSoundMgr, operator-> is called twice
    JAISound* _ = _6c.operator->();
    _6c->stop(fadeout);

}

u32 Main::getPlayingSequenceID() {
    if(_6c.isSoundAttached())
    {
        return _6c->getID();
    }

    return -1;
}

void Main::prepareStreamBgm(u32) {}

void Main::startStreamBgm(u32) {}

void Main::stopStreamBgm(u32 fadeout) {
        if(!_68.isSoundAttached())
    {
        return;
    }
    // Same as in CharacterSoundMgr, operator-> is called twice
    JAISound* _ = _68.operator->();
    _68->stop(fadeout);
}

u32 Main::getPlayingStreamID() {
    if(_68.isSoundAttached())
    {
        if(_68->getCount() != 0u)
        {
            return _68->getID();
        }
    }

    return -1;
}

void Main::setInvincibleBgm(u8, u8) {}

void Main::clearInvincibleBgm(u8, u8) {}

void Main::startInvincibleBgm(u8, bool) {}

void Main::checkBgm() {}

void Main::startSystemSe(u32 se) {
    JAISoundHandle* handle;

    handle = _94->getHandleSoundID(se);
    if(handle == NULL)
    {
        handle = _94->getFreeHandle();
    }
    mMgr->startSound(se, handle, NULL);
}

void Main::stopSystemSe(u32 se) {
    JAISoundHandle* handle = _94->getHandleSoundID(se);
    if(handle && handle->isSoundAttached())
    {
        handle->operator->()->stop();
    }
}

void Main::startRaceSystemSe(u32 se) {
    if(Parameters::getDemoMode() || (u8)Parameters::getRaceMode() == 3)
    {
        return;
    }

    JAISoundHandle* handle = _94->getHandleSoundID(se);
    if(handle == NULL)
    {
        handle = _94->getFreeHandle();
    }
    mMgr->startSound(se, handle, NULL);
}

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
