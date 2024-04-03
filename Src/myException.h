// myException.h

// Copyright (C) hoshim
//***************************************************************************
// System Name : CmyException
// Comment     : Exception 처리 클래스
//
// Creation    : hoshim 2006-05-17 오전 10:32:00
//***************************************************************************

#pragma once

class CmyException
{

public:

	const TCHAR* m_pszExceptionCode;
	const TCHAR* m_pszFile;
	int m_iLine;

	CmyException(const TCHAR* pszCode,const TCHAR* pszFile,int iLine)
	{
		m_pszExceptionCode = pszCode;
		m_pszFile = pszFile;
		m_iLine = iLine;
	}

	const TCHAR* GetCode(){return m_pszExceptionCode;}
	const TCHAR* GetFile(){return m_pszFile;}
	int GetLine(){return m_iLine;}
};




#define MY_EXCEPTION(CODE)	{throw CmyException(CODE,__FILE__,__LINE__);}




/*
 *	

usage:

	try{
		MY_EXCEPTION("test");
	}
	catch (CmyException em) 
	{
		TCHAR szBuf[100];
		sprintf(szBuf,"MY_EXCEPTION : %s(%d) : %s\n",em.GetFile(),em.GetLine(),em.GetCode());
		printf(szBuf);
	}

 */