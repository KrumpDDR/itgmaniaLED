#ifndef JudgmentOutput_H
#define JudgmentOutput_H

#include <queue>
#include <string>
#include <vector>

#include "Preference.h"
#include "RageThreads.h"
#include "RageTimer.h"
#include "GameConstantsAndTypes.h"
#include "NoteTypes.h"


struct JudgmentOutputFrame {
    TapNote tn; //All the properties of the tap note
    int iRow;
    int iTrack;
    TapNoteScore tns;
    float fTapNoteOffset;
    uint8_t playerNum; //player number from Player class directly. Value in tn seems wrong.
    uint8_t msgType; //JudgmentMsgType
    uint8_t styleType;
    HoldNoteScore hns;
};


enum JudgmentMsgType : uint8_t {
    JudgmentMsgTypeNoteScore = 0,
    JudgmentMsgTypeDownbeat = 1,
    JudgmentMsgReqPlayerNum = 2,
    JudgmentMsgTypeSongCleared = 3,
    JudgmentMsgTypeSongFailed = 4,
    JudgmentMsgTypeHoldInfo = 5,
    JudgmentMsgTypeMineInfo = 6
};


extern bool m_JudgmentOutputShutdown;
extern RageThread m_JudgmentOutputThread;
extern RageEvent* m_JudgmentOutputMutex;
extern std::queue<JudgmentOutputFrame> m_JudgmentOutputQueue;

//global to prevent outputting multiple fail LED signals during gameplay.
extern uint8_t p1FailShown;
extern uint8_t p2FailShown;

//spawn the thread
extern void JudgmentOutputInit(void); //executed in Player constructor, for better or for worse
//kill the thread
extern void JudgmentOutputShutdown(void); //executed in Player deconstructor
//signal the thread with a new judgment event
extern void JudgmentOutputSend(TapNote tn, int iRow, int iTrack, TapNoteScore tns, float fTapNoteOffset, uint8_t playerNum, uint8_t styleType, uint8_t JudgmentMsgType = JudgmentMsgTypeNoteScore); //executed in Player::SetJudgment
extern void JudgmentOutputSend(uint8_t playerNum, uint8_t msgType, uint8_t styleType);
extern void JudgmentOutputSend(uint8_t playerNum, uint8_t msgType, uint8_t styleType, int iTrack, HoldNoteScore hns);
extern void JudgmentOutputSend(uint8_t playerNum, uint8_t msgType, uint8_t styleType, int iTrack, TapNoteScore tns);

#endif //JudgmentOutput_H
