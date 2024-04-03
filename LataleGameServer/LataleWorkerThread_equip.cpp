#include "stdafx.h"

#include "LaTaleWorkerThread.h"
#include "LT_Error.h"

#include "pc.h"
#include "PCManager.h"

#include "LTAutoPtr.h"


// (EQ_ONE_PIECE가 입혀지는 경우,EQ_BLOUSE,EQ_PANTS는 벗게됨)
// 
DEFINE_PACKET_PROC2(EQUIP_CS_CHANGE,pPC)
{
	pBuffer; dwLen;

	assert(false && "사용되지 않는 패킷");

	//CLTAutoPtr<CPC> apPC(pPC);

	//RESULTCODE resultCode	= LT_NO_ERROR;
	//CHARID charID	= pPC->GetCharID();

	//INT16	 		numEquips = 1;
	//CHAR_EQUIPMENT	weaponEquip;

	//GETDATA(&weaponEquip,sizeof(CHAR_EQUIPMENT));

	//pPC->ChangeWeaponEquipment(&weaponEquip);

	//CPacketComposer packet(EQUIP_SC_CHANGE);
	//packet << resultCode;
	//if(resultCode == LT_NO_ERROR)
	//{
	//	packet << charID << numEquips;
	//	packet.PushBack(&weaponEquip,sizeof(CHAR_EQUIPMENT)*numEquips);
	//}
	//SENDPACKET2(pPC,packet);

	//if(resultCode == LT_NO_ERROR)
	//{
	//	BROADCASTPACKET(packet,0);
	//}
}
DEFINE_PACKET_END()


DEFINE_PACKET_PROC2(EQUIP_CS_DEFAULT_CHANGE,pPC)
{
	pBuffer; dwLen;

	assert(false && "사용되지 않는 패킷");

	//CLTAutoPtr<CPC> apPC(pPC);

	//RESULTCODE resultCode	= LT_NO_ERROR;
	//CHARID charID	= pPC->GetCharID();

	//INT16	 		numEquips = 1;
	//CHAR_EQUIPMENT	baseEquip;

	//GETDATA(&baseEquip,sizeof(CHAR_EQUIPMENT));

	//pPC->ChangeBaseEquipment(&baseEquip);

	//CPacketComposer packet(EQUIP_SC_DEFAULT_CHANGE);
	//packet << resultCode;
	//if(resultCode == LT_NO_ERROR)
	//{
	//	packet << charID << numEquips;
	//	packet.PushBack(&baseEquip,sizeof(CHAR_EQUIPMENT)*numEquips);
	//}
	//SENDPACKET2(pPC,packet);

	//if(resultCode == LT_NO_ERROR)
	//{
	//	BROADCASTPACKET(packet,0);
	//}
}
DEFINE_PACKET_END()
