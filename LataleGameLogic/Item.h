#pragma once 

//////////////////////////////////////////////////////////////////////////
//	
//	OPT_TYPE	enum	: 옵션타입정의.
//	OPT			struct	: 인스턴스 아이템이 가진 옵션정보를 담을 단위.
//	CItem		class	: 개별 인스턴스 아이템 
//
//

#include "../LataleGameServer/BaseEntity.h"
#include "ItemStruct.h"
#include "../LataleGameServer/Serial.h"
#include "ItemInfo.h"


class CItem : public CBaseEntity
{

public:
	
	CItem();
	CItem(const CItem &SrcItem);
	virtual ~CItem();

	void			Reset();
	// 기본 Set 인터페이스

	bool			MakeITEM(ITEM *tItem);				// copy to ITEM from this for Packet
	bool			MakeDBData(ITEM_DATA *tItem);		// copy to DBData from this for DB
	
	void			SetInfo		( ITEM_DATA &tItemInfo);		// 디비든 어디든 하여튼 외부의해 세팅되는 값
    void			SetItemID	( ITEMID  iItemID		)		{ m_iItemID = iItemID;	}
	void			SetBackPrice( int iPrice			)		{ m_iBackPrice = iPrice;	}
    void			SetCount	( UINT8 iCount			)		{ m_iStackCount = iCount;	}
	void			SetRare		( UINT8 iRare			)		{ m_iRare = iRare;		}
	void			SetOpt		( UINT8	iOptPos, PACK_OPT Opt)	{ m_Opt[iOptPos] = Opt; } // 옵션부여 // 해당항목은 한번 붙이면 땡
	void			SetItemNo   ( ITEMNO iItemNo		)		{ m_iItemNo = iItemNo ;	}
	void			SetOptPoint ( short iOptPoint		)		{ m_iOptPoint = iOptPoint;}
	void			SetLifeTime ( int iLifeTime		)			{ m_iLifeTime = iLifeTime;}
	void			SetLoadingTime(time_t tmLoadingTime)		{ m_tmtLoadingTime = tmLoadingTime;}
	void			SetDBWorking( bool bDBWorking		)		{ m_bDBWorking = bDBWorking; }
	void			SetOwner	(CHARID	iCharID)				{ m_iOwnerID = iCharID;}
	void			SetPosContainer(CONTAINER_TYPE ContainerType){m_iPosContainer = ContainerType;}
	void			SetPosSlot	(UINT8		iSlot		)		{m_iPosSlot = iSlot;}
	void			SetItemExp	( INT64 iItemExp		) { m_iItemExp = iItemExp;	}
	void			SetItemSP	( INT16 iItemSP			) { m_iItemSP = iItemSP;	}
	void			AddItemExp	( INT64 iItemExp		) { m_iItemExp += iItemExp;	}

	PACK_OPT		*GetOpt(UINT8 iOptSlot = 0) { return &m_Opt[iOptSlot];		}
	ITEMID			GetItemID()					{ return m_iItemID;				}
	UINT8			GetStackNow()				{ return (UINT8) m_iStackCount;	}
	UINT8			GetRare()					{ return (UINT8) m_iRare;		}
	int				GetBackPrice()				{ return m_iBackPrice;	}
	short			GetOptPoint()				{ return m_iOptPoint;	}
	int				GetRemainTime()				;
	int				GetLifeTime()				{ return m_iLifeTime;	}
	ITEMNO			GetItemNo()					{ return m_iItemNo;		}
	INT64			GetItemExp()				{ return m_iItemExp;	}
	INT16			GetItemSP()					{ return m_iItemSP;	}
	bool			CheckDBWorking()			{ return m_bDBWorking;	}
	bool			CheckData(ITEM *pItem)					;

	int				AddCount(int iCount);
	void			Debug();

	CHARID			GetOwner()				{ return m_iOwnerID ;}
	CONTAINER_TYPE	GetPosContainer()	{ return m_iPosContainer;}
	UINT8			GetPosSlot(){return m_iPosSlot;}


	bool			IsValid()					
	{ 
		if(GetStackNow() == 0) return false;
		if(m_iItemNo <= 0) return false; 
		if(m_iItemID <= 0) return false; 
		return true;
	}

protected:

	ITEMNO				m_iItemNo;				// DB Key ID
	ITEMID				m_iItemID;				// Item Type ID
	int					m_iStackCount;			// 갯수.
	int					m_iRare;				// 레어도
	PACK_OPT			m_Opt[MAX_ITEM_OPT];	// 아이템 옵션정보
	short				m_iOptPoint;			// 옵션 확률값이 영향을 받음.
	int					m_iBackPrice;
	bool				m_bDBWorking;			// 2005.11.21 dhpark 루팅에서 DB작업중에 락을 걸기 위해서 추가합니다.

	// 시간 관련
	//tm				m_tmStartTime;			// 최초 세팅 시간 : 디비기준 타임 메모리 타임값 세팅불가
	time_t				m_tmtLoadingTime;		// 아이템의 로딩(시작) 타임
	int					m_iLifeTime;			// 남은시간 (초단위)
	
	// 소유주
	CHARID				m_iOwnerID;

	// 위치
	CONTAINER_TYPE		m_iPosContainer;
	UINT8				m_iPosSlot;

	// 2006.10.30 dhpark 펫 관련
	INT64				m_iItemExp;
	INT16				m_iItemSP;

};


 


