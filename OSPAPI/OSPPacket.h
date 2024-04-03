// OSPPacket.h

#pragma once

#define LEN_COMMAND			1023
#define LEN_ACTOZ_STRING	3





class COSPPacket
{
public:
	COSPPacket(void);
	virtual ~COSPPacket(void);

	int GetLength() {return (int)_tcslen(m_szCommand);}
	TCHAR* GetBuffer() {return m_szCommand;}

	void Reset() {memcpy(m_szCommand,0,sizeof(m_szCommand)); m_byteFieldCount = 0;}
	void SetCommand(OSPCommandID_V21 commandID);
	void PushBack(TCHAR* pszParam);					// convert to actoz string
	void PushBack_Raw(TCHAR* pszParam);				// not convert
	void PushBack(UINT uiPatam);
	void Finalize();

	bool ParseStringEx(const TCHAR* pszString,const int nLen,TCHAR pszStringList[][LEN_COMMAND],int nMaxCount,int& nPrecessedBytes);

	TCHAR* FormatDate(time_t tms);

#ifdef _DEBUG
	void Dump();
#endif

	TCHAR* EncodeToActozString(TCHAR* pszString);							// ASCII ==> Actoz string
	TCHAR* DecodeFromActozString(TCHAR* pszActozString);					// ASCII <== Actoz string

private:

	const TCHAR* GetActozString(TCHAR c);

	TCHAR m_szCommand[LEN_COMMAND+1];
	TCHAR m_szTempBuffer[LEN_COMMAND+1];

	BYTE m_byteFieldCount;
};

extern TCHAR* g_pszOSPCommandID_V21[MAX_COMMAND_ID+1];

/*

using:

	COSPPacket packet;
	packet.SetCommand(G2O_GAME_LOGIN);
	packet.AddParam(id);
	packet.AddParam(pw);
	packet.Finalize();

*/