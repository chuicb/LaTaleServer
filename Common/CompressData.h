#pragma once

const int c_iCOMPRESS_BUF_LEN = 4096;
class CCompressData
{
public:
	CCompressData(void);
public:
	virtual ~CCompressData(void);

	void Init();

	bool Add(TCHAR* pszStr);
	bool Add(int iValue);

	UINT32	GetLength(){return m_uiIndex;}
	TCHAR*	GetBuffer(){return m_szData;}
	int		GetLastError(){return m_iError;}

private:
	TCHAR	m_szData[c_iCOMPRESS_BUF_LEN];
	UINT32	m_uiIndex;

	int		m_iError;
};
