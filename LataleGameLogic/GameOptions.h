/*
 *	
	캐릭터별 게임 옵션을 설정하고 관리

 */

// GameOptions.h

#pragma once

//typedef struct _GAME_OPTIONS
//{
//	UINT16 Whisper:1;				// 귓속말 허용
//	UINT16 FriendInvitation:1;		// 친구 초대 허용
//	UINT16 OnlineStatus:1;			// 온라인 상태 전송 허용
//	UINT16 TradeRequest:1;			// 거래 요청 허용
//	UINT16 TeamInvitation:1;		// 팀 초대 허용
//	UINT16 dummy:3;
//
//}GAME_OPTIONS;

class CGameOptions
{
public:
	CGameOptions(void);
	virtual ~CGameOptions(void);

	//enum GAME_OPTION{ALLOW_WHISPER,ALLOW_FRIEND_INVITATION,ALLOW_ONLINE_STATUS,ALLOW_TRADE_REQUEST,ALLOW_TEAM_INVITATION,MAX_GAME_OPTIONS};

	void Set(int iGameOptions) {m_iGameOptions = iGameOptions;}
	int Get(){return m_iGameOptions;}

	//void Allow(int eGameOption,bool bAllow = true);
	bool IsAllowed(int eGameOption);


private:
	int	m_iGameOptions;
	//GAME_OPTIONS m_uiGameOptions2;
};


/*
 *	

 Using:

	CGameOptions option;
	bool bOK;
	option.Set(0x01F);

	option.Allow(CGameOptions::ALLOW_FRIEND_INVITATION,false);
	option.Allow(CGameOptions::ALLOW_TRADE_REQUEST,false);

	bOK = option.IsAllowed(CGameOptions::ALLOW_WHISPER);
	bOK = option.IsAllowed(CGameOptions::ALLOW_FRIEND_INVITATION);
	bOK = option.IsAllowed(CGameOptions::ALLOW_ONLINE_STATUS);
	bOK = option.IsAllowed(CGameOptions::ALLOW_TRADE_REQUEST);
	bOK = option.IsAllowed(CGameOptions::ALLOW_TEAM_INVITATION);

	option.Allow(CGameOptions::ALLOW_TEAM_INVITATION,false);
	bOK = option.IsAllowed(CGameOptions::ALLOW_TEAM_INVITATION);
	option.Allow(CGameOptions::ALLOW_TEAM_INVITATION);
	bOK = option.IsAllowed(CGameOptions::ALLOW_TEAM_INVITATION);


 */