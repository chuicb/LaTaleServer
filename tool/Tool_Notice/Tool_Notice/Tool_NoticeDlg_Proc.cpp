// Tool_NoticeDlg_Proc.cpp : implementation file
//

#include "stdafx.h"
#include "Tool_Notice.h"
#include "Tool_NoticeDlg.h"
#include "Util.h"

#include "ConnectorGM2TS.h"
extern CConnectorGM2TS g_Connector[IDCINFO_MAX_IDC];

TCHAR* g_pszTimeFormat = "%04d/%02d/%02d %02d:%02d:%02d";

#define TIMEUINT_SECOND			(1000)
#define TIMEUINT_MINUTE			(1000*60)

#define TIMEUNIT_T1_STEP		(100)
#define TIMEUNIT_T3_STEP		(100)

// for testing
//#ifdef TIMEUINT_MINUTE
//	#undef  TIMEUINT_MINUTE
//	#define TIMEUINT_MINUTE			TIMEUINT_SECOND
//#endif


/*

	Start -- STEP_1[TIMER_T1(DelayedTime)] --> STEP_2[ SENDNOTICE_JOB ] -- STEP_3[TIMER_T3(RepeatTime)] --> STEP_2[ SENDNOTICE_JOB ]


	[ SENDNOTICE_JOB ]
		
		[Message_1] -- TIME_T2(displayTime) --> [Message_2] -- displayTime --> ...

*/


//////////////////////////////////////////////////////////////////////////
// Start
void CTool_NoticeDlg::OnBnClickedNoticeStart()
{
	// 2007.10.17 dhpark 접속된 서버가 없을경우 에러추가
	bool bConnected = false;
	for(int i=0;i<g_nIDCCount;++i)
	{
		if(g_Connector[i].IsConnected())
		{
			bConnected = true;
			break;
		}
	}
	if(false == bConnected)
	{
		MessageBox("Not found connected server!!!","Warning",MB_OK | MB_ICONWARNING);
		return;
	}

	if(m_ctrlMsgList.GetCount() == 0)
	{
		MessageBox("Insert any messages!!!","Warning",MB_OK | MB_ICONWARNING);
		return;
	}

	TRACE("[%d] ------------------------------------\n",GetTickCount());

	m_ctrlSendLog.ResetContent();

	TCHAR szCurTime[50];
	GetCurDateTimeStr(szCurTime,g_pszTimeFormat);

	CString sSendLog;
	sSendLog.Format("[%s] Start --- ",szCurTime);
	m_ctrlSendLog.AddString(sSendLog);

	Notice_Step1();
	EnableWindow_ReservationType(TRUE);
}

// Stop
void CTool_NoticeDlg::OnBnClickedNoticeStop()
{
	KillTimer(TIMER_T1);

	if(m_iReservationType == 1)
	{
		KillTimer(TIMER_T1_STEP);
		m_ctrlProgress_ReservedTime.SetRange(0,0);
	}

	Notice_Stop();
	EnableWindow_ReservationType(FALSE);
}

//////////////////////////////////////////////////////////////////////////


void CTool_NoticeDlg::OnTimer(UINT_PTR nIDEvent)
{
	switch(nIDEvent)
	{
		case TIMER_T0:			// base tick
			{
				for(int i=0;i<g_nIDCCount;++i)
				{
					g_Connector[i].CheckEvent(1);
					if(g_Connector[i].IsConnected())
					{
						g_Connector[i].SendFromQueue();
					}
				}

				if(m_bNoticeStarted)
				{
					EnableWindow_ReservationType(TRUE);
				}
			}
			break;
//////////////////////////////////////////////////////////////////////////
// STEP_1
		case TIMER_T1:			// reservation time (minutes)
			{
				KillTimer(TIMER_T1_STEP);
				KillTimer(TIMER_T1);

				TRACE("[%d] TIMER_T1\n",GetTickCount());

				Notice_Step2();
				EnableWindow_ReservationType(FALSE);

			}
			break;
		// Reservation Time Discounting
		case TIMER_T1_STEP:		// progressbar for T1
			{
				int iRemainedTime = m_dwExpireTimeForT1 - GetTickCount();
				if(iRemainedTime > 0)
				{
					m_iReservationCounting = max(0,iRemainedTime / TIMEUINT_SECOND);
					m_ctrlProgress_ReservedTime.SetPos(m_iReservationCounting);
					UpdateData(FALSE);
				}
			}
			break;

//////////////////////////////////////////////////////////////////////////
// STEP_2
		case TIMER_T2:
			{
				KillTimer(TIMER_T2);
				TRACE("[%d] TIMER_T2\n",GetTickCount());

				if(m_iCurrentIndex_Sending > 0)
					Notice_Step2();
				else
					Notice_Step3();
			}
			break;

//////////////////////////////////////////////////////////////////////////
// STEP_3

		case TIMER_T3:			// Repeat Period time(minutes)
			{
				KillTimer(TIMER_T3_STEP);
				KillTimer(TIMER_T3);

				TRACE("[%d] TIMER_T3\n",GetTickCount());
				if(m_iRepeatTimes_Remained > 0)
				{
					Notice_Step2();
				}
				else
				{
					Notice_Stop();
					EnableWindow_ReservationType(FALSE);
				}
			}
			break;
		// Repeat period
		case TIMER_T3_STEP:		// progressbar for T3
			{
				TRACE("[%d] TIMER_T3_STEP\n",GetTickCount());

				int iRemainedTime = m_dwExpireTimeForT3 - GetTickCount();
				if(iRemainedTime > 0)
				{
					m_iRepeatWaitCounting = max(0,iRemainedTime / TIMEUINT_SECOND);
					m_ctrlProgress_RepeatPeriod.SetPos(m_iRepeatWaitCounting);
					UpdateData(FALSE);
				}
			}
			break;
//////////////////////////////////////////////////////////////////////////
		default:
			break;
	}

	CDialog::OnTimer(nIDEvent);
}

bool CTool_NoticeDlg::Notice_Stop()
{
	m_bNoticeStarted = false;

	m_dwExpireTimeForT1 = 0;
	m_dwExpireTimeForT3 = 0;
	m_iReservationCounting = 0;
	m_iRepeatWaitCounting = 0;

	m_iCurrentIndex_Sending = 0;

	return true;
}

void CTool_NoticeDlg::Notice_Step1()
{
	TRACE("[%d] Notice_Step1()\n",GetTickCount());

	if(m_bNoticeStarted)
		return;

	m_bNoticeStarted = true;
	m_dwExpireTimeForT1 = 0;
	m_dwExpireTimeForT3 = 0;

	UpdateData();

	m_iRepeatTimes_Remained = m_iRepeatTimes+1;

	int iTime_T1 = m_iTime_T1 * TIMEUINT_MINUTE;	

	if(m_iReservationType == 1)
	{
		iTime_T1 = m_iTime_T1 * TIMEUINT_MINUTE;	

		SetTimer(TIMER_T1_STEP,TIMEUNIT_T1_STEP,NULL);
		m_dwExpireTimeForT1 = iTime_T1 + GetTickCount();

		m_ctrlProgress_ReservedTime.SetRange(0,m_iTime_T1 * TIMEUINT_MINUTE / TIMEUINT_SECOND);
		//m_ctrlProgress_ReservedTime.SetRange(0,m_iTime_T1);
	}
	else if(m_iReservationType == 0)								// Immediately sending (0.1초 정도 후)
	{
		iTime_T1 = 100;
	}

	SetTimer(TIMER_T1,iTime_T1,NULL);
}

void CTool_NoticeDlg::Notice_Step2()
{
	TRACE("[%d] Notice_Step2()\n",GetTickCount());

	m_iReservationCounting = 0;
	m_ctrlProgress_ReservedTime.SetPos(m_iReservationCounting);
	m_iRepeatWaitCounting = 0;
	m_ctrlProgress_RepeatPeriod.SetPos(m_iRepeatWaitCounting);
	UpdateData(FALSE);

	//20071106 mjson 메세지가 1개 이상일때 반복적으로 안보내지는 버그 수정
	//--m_iRepeatTimes_Remained;

	if(m_bNoticeStarted)
	{
		// 다음 메세지 전송
		Notice_Step2_SendNextMsg();

		int iTime_T2 = m_iTime_T2 * TIMEUINT_SECOND;
		SetTimer(TIMER_T2,iTime_T2,NULL);
	}
}

bool CTool_NoticeDlg::Notice_Step2_SendNextMsg()
{
	UpdateData();

	SEND_NOTICE_OPTION option;
	option.worldID = 0;					// 0(all)
	option.serverID = 0;				// 0(all)
	option.displayTime = m_iTime_T2;	// 0(forever), sec
	option.optionFlags = 0;				// reserved. display 효과 용도(캄박임,칼라,...)

	int iOptionIndex = m_ctrlOption.GetCurSel();
	if(iOptionIndex != CB_ERR)
	{
		option.optionFlags = (UINT8)m_ctrlOption.GetItemData(iOptionIndex);
	}
	else 
		option.optionFlags = 0;

	CPacketComposer packet(TOOL_CS_NOTICE);
	DECLARE_VAR(TCHAR,szMsg,MAX_CHATMSG_LEN);
	UINT16 uiLen = 0;

	CString sMsg;
	m_ctrlMsgList.GetText(m_iCurrentIndex_Sending,sMsg);

	uiLen = sMsg.GetLength();
	uiLen = min(uiLen,MAX_CHATMSG_LEN-1) + 1;		// include NULL

	_tcsncpy(szMsg,sMsg.GetBuffer(),uiLen);

	for(int i=0;i<g_nIDCCount;++i)
	{
		packet.Init(TOOL_CS_NOTICE);
		packet << option.worldID<< option.serverID << option.displayTime << option.optionFlags << uiLen;
		packet.PushBack(szMsg,uiLen);

		g_Connector[i].SendBufferEx(packet.GetBuffer(),packet.GetLength());

	}	

	TCHAR szCurTime[50];
	GetCurDateTimeStr(szCurTime,g_pszTimeFormat);

	CString sSendLog;
	sSendLog.Format("[%s] [%d] %s",szCurTime,m_iCurrentIndex_Sending,szMsg);
	m_ctrlSendLog.AddString(sSendLog);

	TRACE("[%d] Notice_Step2_SendNextMsg() : [%d][%s]\n",GetTickCount(),m_iCurrentIndex_Sending,szMsg);

	++m_iCurrentIndex_Sending; // 메세지리스트 인덱스

	if(m_iCurrentIndex_Sending >= m_ctrlMsgList.GetCount())
	{
		m_iCurrentIndex_Sending = 0;
		return false;					// 모든 메세지 전송 완료
	}

	return true;						// 전송 계속
}


void CTool_NoticeDlg::Notice_Step3()
{
	TRACE("[%d] Notice_Step3()\n",GetTickCount());

	//모든 메세지 전송 완료
	m_iCurrentIndex_Sending = 0;

	//20071106 mjson 메세지가 1개 이상일때 반복적으로 안보내지는 버그 수정
	--m_iRepeatTimes_Remained;

	// 반복하기
	if(m_iRepeatTimes_Remained > 0)
	{
		int iTime_T3 = m_iTime_T3 * TIMEUINT_MINUTE;
		SetTimer(TIMER_T3,iTime_T3,NULL);
		SetTimer(TIMER_T3_STEP,TIMEUNIT_T3_STEP,NULL);

		m_dwExpireTimeForT3 = iTime_T3 + GetTickCount();
		//m_ctrlProgress_RepeatPeriod.SetRange(0,m_iTime_T3);
		m_ctrlProgress_RepeatPeriod.SetRange(0,m_iTime_T3 * TIMEUINT_MINUTE / TIMEUINT_SECOND);
	}
	else	// 전송 끝내기
	{
		m_iRepeatTimes_Remained = 0;

		int iTime_T3 = 100;
		SetTimer(TIMER_T3,iTime_T3,NULL);

		m_ctrlProgress_RepeatPeriod.SetRange(0,0);
	}
}