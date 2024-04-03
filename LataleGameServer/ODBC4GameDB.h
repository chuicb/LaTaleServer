#pragma once

#include "CODBCQuery.h"
#include "BaseAbility.h"
//#include "../LataleGameLogic/CharFactory.h"
#include "../LataleGameLogic/DataStructure.h"
#include "../LataleGameLogic/ExpManager.h"
#include "../LataleGameLogic/MobManager2.h"
#include "../LataleGameLogic/EffectManager.h"
#include "../LataleGameLogic/EventManager.h"
#include "../LataleGameLogic/PCSkill.h"
#include "../LataleGameLogic/CashShopInfo.h"
#include "../LataleGameLogic/AuctionTypes.h"
#include "./NPCManager.h"
#include "./PetShop.h"
#include "./Pet.h"

class CPC;
class CFriendList;
class CBlockList;

//
enum SAVE_MODE{SAVE_UPDATE, SAVE_INSERT,SAVE_DELETE};


class CODBC4GameDB : public CODBCQuery
{
public:
	CODBC4GameDB(void);
	virtual ~CODBC4GameDB(void);


	//////////////////////////////////////////////////////////////////////////
	//
	// Static Data Load
	//

    // DB -> LDT 로드로 변경됨에 의하여 삭제 가능성 매우 높음.
	
	//bool ExGetItemInfo(DB_ITEM_INFO &ItemInfo);
	//bool ExGetEffectInfo(CEffectInfo &tData);
	//bool ExGetLevelUpInfo(UINT16  &iLv,UINT8 &ClassType,PC_STAT &tStat);
	//bool ExGetExpInfo(UINT16  &iLv,EXP_INFO &tExpInfo);
	//bool ExGetMOBInfo(MOBInfo* pMobInfoList,int maxCount,int& nCount);								// MOBInfo 질의
	//bool ExGetMOBArrangeInfo(MOBArrangeInfo* pMobArrnageInfoList,int maxCount,int& nCount);			// MOB 배치 정보 질의
	//bool ExGetMOBLootingInfo(MOBLootingInfo* pMobLootingInfoList,int nMaxCount,int& nCount);		// MOB Looting 정보 질의

	//
	//////////////////////////////////////////////////////////////////////////

	// GameOptions
	//bool GameOption_Get(UINT32 charID,int& iGameOptions);
	//bool GameOption_Set(UINT32 charID,int iGameOptions);

	// Friend List
	bool FriendList_Add(int& resultCode, int CharID, FRIEND_INFO& friendInfo);
	bool FriendList_Add3(int& resultCode,FRIEND_INFO& friendInfo1, FRIEND_INFO& friendInfo2);
	bool FriendList_Check(UINT32 charID,TCHAR* pszFriendName,int& resultCode,USERID& uiFriendUserID, CHARID& uiFriendCharID);
	bool FriendList_Delete(UINT32 charID,TCHAR* pszFrieldName);
	bool FriendList_GetList(UINT32 uiCharID,CFriendList& friendList);

	// Block List
	bool BlockList_Add(UINT32 charID,TCHAR* pszBlockName,int& resultCode);
	bool BlockList_Delete(UINT32 charID,TCHAR* pszBlockName);
	bool BlockList_GetList(UINT32 uiCharID,CBlockList& blockList);

	// Execute Query 
#ifdef _ADD_WEDDING
	bool ExGetPCBasic(TCHAR* pszCharName,USERID& userID,DBDataPC &PCInfo, TIMESTAMP_STRUCT& CurrTime, TIMESTAMP_STRUCT& WeddingPartingTime);
#else
	bool ExGetPCBasic		(TCHAR* pszCharName,USERID& userID,DBDataPC &DBDataPC, TIMESTAMP_STRUCT& CurrTime);
#endif
	bool ExGetPCItem2		(CHARID /*uiCharID*/, DBPCItem &/*DBPCItem*/);
	//bool ExGetUserItem		(USERID iUserID, DBPCItem &/*DBPCItem*/, UINT8 ContainerType);
	bool ExGetUserItem2		(USERID iUserID, DBPCItem &/*DBPCItem*/, UINT8 ContainerType);
	bool ExGetPCSkill		(CHARID /*uiCharID*/,CHAR_SKILL &tSkill);
    //bool ExGetPCQuickSlot	(CHARID /*uiCharID*/, UINT8& uiTabIndex, QUICK_SLOT QuickSlot[]);
	bool ExGetPCQuickSlot2	(CHARID /*uiCharID*/, UINT8& uiTabIndex, QUICK_SLOT QuickSlot[]);
	bool ExGetPCTitle		(CHARID iCharID, UINT32& rTitleID);
	bool ExGetPCMission		(CHARID iCharID, MISSION& stMission);
	bool ExGetPCQuest		(CHARID iCharID, QUEST& stQuest);
	bool ExGetPCContainer	(CHARID iCharID, CONTAINER_SLOT_INFO ExtendInfo[]);
	bool ExGetPCEffect		(CHARID iCharID, EFFECT_DATA &EffectData);
	bool ExGetWishList		(USERID iUserID, int& rPackageID);

	bool ExGetPCEvent() { return true;}
	bool ExGetPCQuest() { return true;}
	
	bool ExSetPCItem2(USERID iUserID, CHARID iCharID, DBPCItem &tItemData); // Reneal 버전.
	bool ExSetPCSkill(CHARID iCharID, CHAR_SKILL &tSkill, short iBaseLv, INT8 iCheckSave, short iSkillPoint);
	bool ExLearnPCSkill(CHARID iCharID, CHAR_SKILL &tSkill, short iBaseLv, INT8 iCheckSave, short iSkillPoint, DBPCItem& tTrashItemData, __int64 iCurEly);
	bool ExSetPCEffect(CHARID iCharID, EFFECT_DATA &EffectData);
	bool ExDelPCEffect(CHARID iCharID, int iEffectID, UINT8 iEffectLv);
	bool ExUpdatePCEffect(CHARID iCharID, int iEffectID, UINT8 iEffectLv);
	bool ExSetSkillExtnededPoint(CHARID iCharID, short iRemainSkillPoint, short iExtendSkillPoint, UINT64 iMoney);
	bool ExInitPCSkill(CHARID iCharID, short iSkillPoint);
	bool ExInitPCItemMixSkill(CHARID iCharID, UINT8	iLv, int iCurExp);
	bool ExInitPCSkill_Selective(CHARID iCharID, UINT32 iInitSave);

	bool ExSetPCEvent();
	bool ExSetPCQuest();
	//bool ExSetPCQuickSlot(CHARID uiCharID, QUICK_SLOT tQuickSlot[]);
	bool ExSetPCQuickSlot2(CHARID uiCharID, QUICK_SLOT tQuickSlot[]);

	// Item
	bool ExUpdateItemPosition(USERID iUserID, CHARID iCharID, int iExist1, DBPCItem &DBItem1, int iExist2, DBPCItem &DBItem2 );
	bool ExUpdateItemCount(DBPCItem &tSrcItemData); 
	bool ExBuyItem( USERID iUserID, CHARID iCharID, __int64 iGMoney, DBPCItem &tItemData);
	bool ExBuyCashItem( USERID iUserID, CHARID iCharID, int iTotalItem, CASHITEM CashItem[]);
	bool ExBuyCashItemForPresent(USERID &iTargetUserID, CHARID &iTargetCharID, TCHAR *pszTargetCharName, USERID &iUserID, CHARID &iCharID, TCHAR *pszCharName, int iTotalItem, PRESENT_CASHITEM tCashItem[],  TCHAR *pszComment, TIMESTAMP_STRUCT& aaa);
	bool ExCheckForCashPresent(USERID& iTargetUserID, TCHAR *pszTargetCharName);
	bool ExGiftItem( USERID iUserID, CHARID iCharID, __int64 iGMoney, DBPCItem &tItemData);
	bool ExSellItem( CHARID iCharID, __int64 iGMoney, DBPCItem &tItemData);
	bool ExDivideItem( USERID iUserID, CHARID iCharID,  DBPCItem &NewDBItem, DBPCItem &SrcDBItem);
	bool ExItemEnchant(CHARID iCharID, UINT8 iMainDel, DBPCItem& MainItem, DBPCItem& MaterialItem);
	bool ExItemEnchant2(CHARID iCharID, UINT8 iMainDel, DBPCItem& MainItem, DBPCItem& MaterialItem, DBPCItem OptItem[]);
	bool ExItemUpgrade2(CHARID iCharID, UINT8 iMainDel, DBPCItem& MainItem, DBPCItem MaterialItem[]);
	bool ExItemUpgrade3(CHARID iCharID, UINT8 iMainDel, DBPCItem& MainItem, DBPCItem MaterialItem[], DBPCItem OptItem[]);
	bool ExItemMix(USERID iUserID, CHARID iCharID, DBPCItem& stItem, DBPCItem MaterialItem[], ITEMMIX_INFO& stItemMixInfo);
	bool ExItemAddTime(CHARID iCharID, DBPCItem& MainItem, UINT8 byChangeStartTime, DBPCItem& MaterialItem);
	bool ExItemUpdateLifeTime(CHARID iCharID, int iNumOfDBPCItem, DBPCItem tDBPCItem[]);
	bool ExBasicFigureItemChange(CHARID iCharID,  DBPCItem& tDBPCItem, DBPCItem& tTrashItem1, DBPCItem& tTrashItem2);
	bool ExItemAddSP(INT64 iMainItemNo, INT16 sMainItemSP, INT64 iMaterialItemNo, UINT8 byMaterialItemCount);
	bool ExItemUse( CHARID iCharID, __int64 iGMoney, DBPCItem &tTrashItemData);
	bool ExItemNPCReward( USERID iUserID, CHARID iCharID, __int64 iGMoney,  DBPCItem tItemData[],  DBPCItem tTrashItemData[], int iPVPPoint);

	/* 2005. 10. 14일 손정이 정리 */
	bool ExAddPCSkill(CHARID iCharID, CHAR_SKILL &tSkill);

	bool ExGetWorldShared(USERID userID, UINT64& uiStorageMoney, int &iOptionalSlot);
	bool ExGetWayPoint(CHARID uiCharID, int* pWayPoint);
	bool ExGetPCGuild(CHARID uiCharID, DBPCGUILD* pDBPCGuild);
	bool ExGetFestival(CHARID charID, FESTIVAL &tFestival);
	bool ExGetPCProfession(CHARID charID, ITEMMIX_INFO& stItemMix);
	bool ExGetPCPVP(CHARID iCharID, PVP_STATUS& stStatus);
	bool ExSetFestival(CHARID iCharID/*, FESTIVAL &Festival*/);
	bool ExGetEventMission(CHARID uiCharID, int* pEventMission);

	// 인벤토리/창고 확장 
	bool ExExtendContainer(CHARID iCharID, CONTAINER_SLOT_INFO tSlotInfo[]);
	bool ExExtendStorage(USERID iUserID, CONTAINER_SLOT_INFO &tSlotInfo);

	// PCStatus
	bool Ex_PCStatus_Money(CHARID CharID, UINT64 uiMoney);
	bool Ex_PCStatus_Exp(CHARID CharID, EXP Exp);
	bool Ex_PCStatus_Pos(CHARID CharID, PCSTATUS_POS* pPos);
	bool Ex_PCStatus_LevelUpDown(CHARID CharID, EXP Exp, UINT16 uiLV, short sSkillPoint, short Stat[]);
	bool Ex_PCStatus_Logout(CHARID CharID, DBDataPC* pDBDataPC);
	bool Ex_PCStatus_Fame(CHARID CharID, short sFame);
	bool Ex_PCStatus_TitleID(CHARID CharID, UINT32 uiTitleID);

	// Storage
	bool Ex_Storage_Money(USERID UserID, CHARID CharID, UINT64 uiMoney, UINT64 uiStorageMoney);

	// Trade
	bool Ex_Trade_Accept(USERID ActUserID, CHARID ActCharID, UINT64 uiActMoney, DBPCItem* pActDBPCItem, USERID RcvUserID, CHARID RcvCharID, UINT64 uiRcvMoney, DBPCItem* pRcvDBPCItem);

	// Quest
	bool Ex_Mission_Insert(CHARID CharID, MISSION* pMission);
	bool Ex_Mission_Update(CHARID CharID, MISSION* pMission);
	bool Ex_Mission_Delete(CHARID CharID, MISSION* pMission);
	bool Ex_Quest_Accept(USERID UID, CHARID CharID, QUEST* pQuest, DBPCItem* pDBPCItem);
	bool Ex_Quest_Cancel(CHARID CharID, QUEST* pQuest);
	bool Ex_Quest_Finish(USERID UID, CHARID CharID, QUEST* pQuest, DBPCItem* pDBPCDelItem, INT64 iExp, INT64 iEly, INT16 sFame, DBPCItem* pDBPCItem);

	// Title
	bool Ex_Title_Insert(CHARID CharID, UINT32 uiTitleID);

	// Wish
	bool Ex_Wish_Insert(USERID iUserID, int iPackageID);
	bool Ex_Wish_Delete(USERID iUserID, int iPackageID);

	// MailBox
	bool MailBox_GetCount(TCHAR* pszCharName,int& nTotalMailEntry);

	// 내부에서 패킷 송신(로긴시 모든 메일 목록을 클라이언트에 전송하기 위함)
	bool MailBox_GetList2(TCHAR* pszCharName,UINT32 uiCharID);
	//bool MailBox_GetList(TCHAR* pszCharName,MAIL_HEADER_ATTACHMENT_SS* mailHeaderInfo,int nMaxMailEntry,int& nTotalMailEntry,CONTAINER_ITEM* containerItem);
	int MailBox_Send(USERID uiUserID, CHARID uiCharID, MAIL_INFO_SS& mailInfo, INT64& iRemainEly,UINT32& uiReceiverUserID,UINT32& uiReceiverCharID, ITEMNO& iAttachedItemNo, DBPCItem& tDBStampItem);
	bool MailBox_Delete(UINT32 uiCharID,UINT64 uiMailID);
	bool MailBox_GetBody(UINT64 uiMailID,TCHAR* pszMemo,UINT8& uiMemoLen);
	//bool MailBox_MoveAttachment(UINT32 uiCharID,UINT64 uiMailID,UINT8 ContainerType,UINT8 SlotIndex,UINT64& uiRemainEly,UINT8& uiMailDeleted);
	bool MailBox_MoveAttachment(UINT32 uiCharID,UINT64 uiMailID, DBPCItem& tDBPCItem,UINT64& uiRemainEly,UINT8& uiMailDeleted);
	int MailBox_Receiver_Check(MAIL_INFO_SS& mailInfo, UINT32& uiReceiverUserID,UINT32& uiReceiverCharID, UINT8 iMaxCount);

	// Mailbox내에서 사용되며, 첨부된 아이템의 정보 얻기 위해 사용됨
	bool Item_GetItemInfo(UINT64 uiItemNo,DBPCItem &tDBPCItem);

	// FreeMarket
	bool Ex_FreeMarket_Buy(USERID ActUserID, CHARID ActCharID, UINT64 uiActMoney, DBPCItem* pActDBPCItem, USERID RcvUserID, CHARID RcvCharID, UINT64 uiRcvMoney);

	// WayPoint
	bool Ex_WayPoint_Find(CHARID CharID, int* pWayPoint);
	bool Ex_WayPoint_Move(USERID UserID, CHARID CharID, DBPCItem* pDBPCDelItem);

	// Lottery
	bool ExLotteryChoice( USERID iUserID, CHARID iCharID, __int64 iGMoney, DBPCItem &tItemData, DBPCItem &tTrashItemData);

	// 아이템 경험치 수정
	bool ExItemExp(INT64 iItemNo, INT64 iItemExp);
	// 아이템 SP 수정
	bool ExItemSP(INT64 iItemNo, INT16 sItemSP);

	// Guild
	bool Ex_Guild_Create(CHARID CharID, UINT8 byGrade, GUILD* pGuild, INT64 iRemainEly, DBPCItem* pDBPCDelItem);
	bool Ex_Guild_Update_Plant(CHARID CharID, INT32 iGNum, UINT32 uiCropID, INT32 iRemainTime, DBPCItem* pDBPCDelItem);
	bool Ex_Guild_Update_NourishItem(CHARID CharID, DBPCItem* pDBPCDelItem);
	bool Ex_Guild_Update_Rank(CHARID CharID, INT32 iGNum, UINT8 byGRank, INT64 iRemainEly, DBPCItem* pDBPCDelItem);
	bool Ex_GuildMember_Update_Point(CHARID CharID, INT32 iGNum, INT32 iGPoint);
	bool Ex_Guild_Update_Mark(CHARID CharID, INT32 iGNum, UINT8* pGRank, INT64 iRemainEly, DBPCItem* pDBPCDelItem);

	// EventMission
	bool Ex_EventMission_Raise(USERID UserID, CHARID CharID, int* pEventMission, DBPCItem* pDBPCItem);

	// Gamble
	bool ExGambleReq( USERID iUserID, CHARID iCharID,  __int64 iGMoney,  DBPCItem tItemData[], DBPCItem tTrashItemData[]);
	bool ExChangeClass( USERID iUserID, CHARID iCharID, __int64 iGMoney,  UINT8 iNewClassType, short iSkillPoint,  DBPCItem tItemData[], DBPCItem& tTrashItemData);

	bool Ex_PVP_Finish(CHARID CharID, PVP_STATUS* pPVP_Status);

	// Auction
	bool ExAuctionCreate( __int64 iCurrEly, AUCTION_SS* pAuction, DBPCItem* pConsumeItem);
	bool ExAuctionBid( __int64 iCurrEly, AUCTION_SS* pAuction, MAIL_INFO_SS& mailInfo);
	bool ExAuctionBuy( __int64 iCurrEly, AUCTION_SS* pAuction, MAIL_INFO_SS& mailInfo, MAIL_INFO_SS& mailInfo2, MAIL_INFO_SS& mailInfo3);

	bool GetData()
	{
		return Fetch();
/*		
		if(!Fetch())
		{
			CloseCursor();
			return false;
		}
		else 
			return true;
*/
	}

	// Chat Room	// 2008/03/20 hoony0109 대화방 진입 이전 위치 저장, 스타일 정보 저장.
	bool Ex_PCStatus_SetPreviousPos(CHARID CharID, PCSTATUS_POS* pPos);
	//bool Ex_PCStatus_GetPreviousPos(CHARID CharID, PCSTATUS_POS& stOutPos);
	bool Ex_SetPCStyle(CHARID CharID, PCSTATUS_STYLE* pStyle);
	bool Ex_GetPCStyle(CHARID CharID, PCSTATUS_STYLE& stStyle);

	// Cool Time
	bool ExSetCoolTime(CHARID iCharID, int iCoolTimeID, int iApplyCoolTime);
	bool ExGetCoolTime(CHARID iCharID, COOLTIME_DATA& tCoolTime);

	// pet detail
	bool ExGetPetDetail(ITEMNO& itemno, t_PetAttr_Info& info);
	bool ExRemovePetDetail(ITEMNO& itemno);
	bool ExSetPetDetail(ITEMNO& itemno, t_PetAttr_Info& info);
	bool ExPetItemGet(ITEMNO& itemno, t_Pet_Shop_Info& info);
	bool ExPetOpenShop(ITEMNO& itemno, UINT32 sServerID, FM_VIEWITEM items[MAX_SLOT]);
	bool ExPetShopBuyItem(ITEMNO& itemno, UINT8 uSlotIndex, USERID userID, CHARID charID, __int64  money, CONTAINER_SLOT& slot, DBPCItem& dbPcItem);
	bool ExPetCloseShop(ITEMNO& itemno);
	bool ExPetSettleShop(ITEMNO& itemno, USERID userID, CHARID charID, __int64 nMoney, t_Pet_Shop_Info_To_House info[MAX_SLOT], DBPCItem& tPCItem);
	bool ExPetGetItemDetail(ITEMNO& itemno, t_Pet_Shop_Info InfoToHouse[MAX_SLOT], DBPCItem& tPCItem);
	
	bool ExPetLoadSkill(ITEMNO& itemNo, t_Pet_Skill& skill);
	bool ExPetLearnSkill(ITEMNO& itemNo, int nSkillID, int nSkillLevel);
	bool ExPetDiscardSkill(ITEMNO& itemNo, int nSkillID, int nSkillLevel);
	bool ExPetUseSSP(ITEMNO& itemNo, int sspUse, int& sspNow);
	bool ExPetAddAddSSP(ITEMNO& itemNo, int addssp);
	bool ExPetCombineSSP(ITEMNO& itemNo, int& sspNow);

	bool ExPetChangeName(ITEMNO& itemNo, char szPetName[LEN_NAME]);
	bool ExPetSetLevelExp(ITEMNO& itemNo, int nLevel, int nExp);
	bool ExPetSetSp(ITEMNO& itemNo, int nSp);
	bool ExPetDelAll(ITEMNO& itemNo);
	bool ExGetMarriageInfo(CHARID uiCharID, DBMARRIAGE& stDBMarriage);
	bool ExCouple(DBMARRIAGE& stDBMarriage);
	bool ExDivorce(DBDIVORCE& stDBDivorce);
	bool ExGetDivorceInfo(CHARID uiCharID, DBDIVORCEINFO& stDBDivorceInfo);
	bool ExDeleteDivorce(UINT32 uiDivorceID, UINT32 uiCharID);

	//wedding
	bool ExGetPCWedding(UINT32 iWeddingID, DBDataPCWedding& stDBInfo);
	bool Ex_Wedding_Create(UINT64& iWeddingID, CHARID ActCharID, CHARID RcvCharID, char* ActCharName, char* RcvCharName, UINT64 iActEly, UINT8 iActElyFlag, DBPCItem* pActDBPCDelItem);
	bool Ex_Wedding_StatUpdate(UINT64& iWeddingID, CHARID ActCharID, UINT8 iStat, UINT64 iActEly, UINT8 iActElyFlag, DBPCItem* pActDBPCDelItem);
	bool Ex_Wedding_LevelUpDown(UINT64 iWeddingID, UINT8 iLv);
	bool Ex_Wedding_UpdateLP(UINT64 iWeddingID, CHARID CharID, int iLP);
	bool Ex_Wedding_Parting(UINT64 iWeddingID, TIMESTAMP_STRUCT& partingTime, CHARID ActCharID, CHARID PartCharID, UINT64 iActEly, UINT8 iActElyFlag, UINT8 oldStatus);
	bool Ex_Wedding_UpdateLPM(UINT64 iWeddingID, int iLPM, UINT8 iLPMUpdateTime);
	bool Ex_Wedding_UpdateChat(UINT64 iWeddingID);

};
