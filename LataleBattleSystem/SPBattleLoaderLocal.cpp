#include <windows.h>
#include <stdlib.h>
#include <crtdbg.h>

#include "SPBattle.h"
#include "SPBattleCluster.h"
#include "SPGameObjectDEF.h"
#include "spbattleloaderlocal.h"

#ifdef _DEBUG
#define new new(_NORMAL_BLOCK,__FILE__, __LINE__)				
#endif

//	attack type 1:SPCharacterAttack ; 2:SPCharacterBeAttacked; 3:SPMonsterAttack; 4:SPMonsterBeAttacked
SPBattleLoaderLocal::SPBattleLoaderLocal(void)
{
	m_pData			= NULL;
	m_DataOffset	= 0;
	m_DataTotalSize = 0;
	m_pIndex		= NULL;
	m_IndexOffset	= 0;
	m_IndexTotalSize = 0;
}

SPBattleLoaderLocal::~SPBattleLoaderLocal(void)
{
	DeAllocBuffer();
}

void SPBattleLoaderLocal::DeAllocBuffer()
{
	m_DataOffset	= 0;
	m_DataTotalSize = 0;
	m_IndexOffset	= 0;
	m_IndexTotalSize = 0;
	if (m_pData)
	{
		delete []m_pData;
		m_pData = NULL;
	}
	if (m_pIndex)
	{
		delete []m_pIndex;
		m_pIndex = NULL;
	}
}

bool SPBattleLoaderLocal::AllocBuffer()
{
	m_DataTotalSize = 50 * 1024 * 1024;
	m_pData = new BYTE[m_DataTotalSize];
	if (m_pData == NULL)
	{
		return false;
	}
	m_DataOffset = 0;

	m_IndexTotalSize = 10 * 1024 * 1024;
	m_pIndex = new BYTE[m_IndexTotalSize];
	if (m_pIndex == NULL)
	{
		DeAllocBuffer();
		return false;
	}
	m_IndexOffset = 0;

	return true;
}
bool SPBattleLoaderLocal::LoadBattleFile(const TCHAR* pszFileName)
{
	if (pszFileName == NULL)
	{
		return false;
	}
	HANDLE hFile = CreateFile(pszFileName, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL); 
	if (hFile == INVALID_HANDLE_VALUE)
	{
		return false;
	}
	t_File_Header fileHeader;
	DWORD dwRead = 0;
	ReadFile(hFile, &fileHeader, sizeof(fileHeader), &dwRead, NULL);
	BYTE *pDataAndIndex = new BYTE[fileHeader.uTotalsize - sizeof(fileHeader)];
	if (pDataAndIndex == NULL)
	{
		return false;
	}

	ReadFile(hFile, pDataAndIndex, fileHeader.uTotalsize - sizeof(fileHeader), &dwRead, NULL);
	BYTE *pIndex = pDataAndIndex;
	BYTE *pData  = pDataAndIndex + fileHeader.uIndexCount * sizeof(t_Index_struct);
	for (unsigned int i = 0; i < fileHeader.uIndexCount; ++i)
	{
		t_Index_struct index = *((t_Index_struct*)(pIndex + i * sizeof(t_Index_struct)));
		BYTE *pCurData = pData + index.uStartOffset;
		BYTE byType = *((BYTE*)pCurData);
		if (byType == 1)
		{
			if (!ReadCharacterAttackToMap(pCurData, index.uEndOffSet - index.uStartOffset, index.uIndex))
			{
				return false;
			}
		}
		else if (byType == 2)
		{
			if (!ReadSPCharacterBeAttackedToMap(pCurData, index.uEndOffSet - index.uStartOffset, index.uIndex))
			{
				return false;
			}
		}
		else if (byType == 3)
		{
			if (!ReadSPMonsterAttackToMap(pCurData, index.uEndOffSet - index.uStartOffset, index.uIndex))
			{
				return false;
			}
		}
		else if (byType == 4)
		{
			if (!ReadSPMonsterBeAttackedToMap(pCurData, index.uEndOffSet - index.uStartOffset, index.uIndex))
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	delete []pDataAndIndex;
	CloseHandle(hFile);
	return true;
}

bool SPBattleLoaderLocal::WriteBattleToBuffer()
{
	if (!AllocBuffer())
	{
		return false;
	}

	SPBattleCluster *pInstance = SPBattleCluster::GetInstance();
	if (pInstance == NULL)
	{
		return false;
	}

	hash_map< unsigned int, SPCharacterAttack >::iterator _ito = pInstance->m_hmCharacterAttack.begin();
	for (_ito = pInstance->m_hmCharacterAttack.begin(); _ito != pInstance->m_hmCharacterAttack.end(); ++_ito)
	{
		t_Index_struct Index;
		Index.uIndex		= _ito->first;
		Index.uStartOffset	= m_DataOffset;
		Index.uEndOffSet	= 0;
		if (m_pIndex + m_IndexOffset + sizeof(t_Index_struct) > m_pIndex + m_IndexTotalSize)
		{
			return false;
		}

		unsigned int uTempsize = 0;
		BYTE  *pbyDataTemp = new BYTE[1024 * 1024];
		//	write base class data to buffer, first
		if (!WriteCharacterAttackToBuffer(pbyDataTemp, 1024 * 1024, &_ito->second, uTempsize))
		{
			return false;
		}
		//	write data to data buffer
		if (m_pData + m_DataOffset + uTempsize > m_pData + m_DataTotalSize)
		{
			return false;
		}
		memcpy(m_pData + m_DataOffset, pbyDataTemp, uTempsize);
		//	update Data offset
		m_DataOffset = m_DataOffset + uTempsize;
		delete []pbyDataTemp;


		//	finally£¬ write correct data offset to index buffer
		Index.uEndOffSet = Index.uStartOffset + uTempsize;
		//	write the index buffer
		memcpy(m_pIndex + m_IndexOffset, &Index, sizeof(t_Index_struct));		

		//	update index offset
		m_IndexOffset = m_IndexOffset + sizeof(t_Index_struct);
	}


	hash_map< unsigned int, vector< SPMonsterAttack > >::iterator _ito1 = pInstance->m_hmMonsterAttack.begin();
	for (_ito1 = pInstance->m_hmMonsterAttack.begin(); _ito1 != pInstance->m_hmMonsterAttack.end(); ++_ito1)
	{
		t_Index_struct Index;
		Index.uIndex		= _ito1->first;
		Index.uStartOffset	= m_DataOffset;
		Index.uEndOffSet	= 0;
		if (m_pIndex + m_IndexOffset + sizeof(t_Index_struct) > m_pIndex + m_IndexTotalSize)
		{
			return false;
		}

		unsigned int uTempsize = 0;
		BYTE  *pbyDataTemp = new BYTE[1024 * 1024];
		//	write base class data to buffer, first
		if (!WriteSPMonsterAttackToBuffer(pbyDataTemp, 1024 * 1024, _ito1->second, uTempsize))
		{
			return false;
		}
		//	write data to data buffer
		if (m_pData + m_DataOffset + uTempsize > m_pData + m_DataTotalSize)
		{
			return false;
		}
		memcpy(m_pData + m_DataOffset, pbyDataTemp, uTempsize);
		//	update Data offset
		m_DataOffset = m_DataOffset + uTempsize;
		delete []pbyDataTemp;


		//	finally£¬ write correct data offset to index buffer
		Index.uEndOffSet = Index.uStartOffset + uTempsize;
		//	write the index buffer
		memcpy(m_pIndex + m_IndexOffset, &Index, sizeof(t_Index_struct));		

		//	update index offset
		m_IndexOffset = m_IndexOffset + sizeof(t_Index_struct);
	}

	hash_map< unsigned int, SPCharacterBeAttacked >::iterator _ito2 = pInstance->m_hmCharacterBeAttacked.begin();
	for (_ito2 = pInstance->m_hmCharacterBeAttacked.begin(); _ito2 != pInstance->m_hmCharacterBeAttacked.end(); ++_ito2)
	{
		t_Index_struct Index;
		Index.uIndex		= _ito2->first;
		Index.uStartOffset	= m_DataOffset;
		Index.uEndOffSet	= 0;
		if (m_pIndex + m_IndexOffset + sizeof(t_Index_struct) > m_pIndex + m_IndexTotalSize)
		{
			return false;
		}

		unsigned int uTempsize = 0;
		BYTE  *pbyDataTemp = new BYTE[1024 * 1024];
		//	write base class data to buffer, first
		if (!WriteSPCharacterBeAttackedToBuffer(pbyDataTemp, 1024 * 1024, &_ito2->second, uTempsize))
		{
			return false;
		}
		//	write data to data buffer
		if (m_pData + m_DataOffset + uTempsize > m_pData + m_DataTotalSize)
		{
			return false;
		}
		memcpy(m_pData + m_DataOffset, pbyDataTemp, uTempsize);
		//	update Data offset
		m_DataOffset = m_DataOffset + uTempsize;
		delete []pbyDataTemp;


		//	finally£¬ write correct data offset to index buffer
		Index.uEndOffSet = Index.uStartOffset + uTempsize;
		//	write the index buffer
		memcpy(m_pIndex + m_IndexOffset, &Index, sizeof(t_Index_struct));		

		//	update index offset
		m_IndexOffset = m_IndexOffset + sizeof(t_Index_struct);
	}

	hash_map< unsigned int, vector< SPMonsterBeAttacked > >::iterator _ito3 = pInstance->m_hmMonsterBeAttacked.begin();
	for (_ito3 = pInstance->m_hmMonsterBeAttacked.begin(); _ito3 != pInstance->m_hmMonsterBeAttacked.end(); ++_ito3)
	{
		t_Index_struct Index;
		Index.uIndex		= _ito3->first;
		Index.uStartOffset	= m_DataOffset;
		Index.uEndOffSet	= 0;
		if (m_pIndex + m_IndexOffset + sizeof(t_Index_struct) > m_pIndex + m_IndexTotalSize)
		{
			return false;
		}

		unsigned int uTempsize = 0;
		BYTE  *pbyDataTemp = new BYTE[1024 * 1024];
		//	write base class data to buffer, first
		if (!WriteSPMonsterBeAttackedToBuffer(pbyDataTemp, 1024 * 1024, _ito3->second, uTempsize))
		{
			return false;
		}
		//	write data to data buffer
		if (m_pData + m_DataOffset + uTempsize > m_pData + m_DataTotalSize)
		{
			return false;
		}
		memcpy(m_pData + m_DataOffset, pbyDataTemp, uTempsize);
		//	update Data offset
		m_DataOffset = m_DataOffset + uTempsize;
		delete []pbyDataTemp;


		//	finally£¬ write correct data offset to index buffer
		Index.uEndOffSet = Index.uStartOffset + uTempsize;
		//	write the index buffer
		memcpy(m_pIndex + m_IndexOffset, &Index, sizeof(t_Index_struct));		

		//	update index offset
		m_IndexOffset = m_IndexOffset + sizeof(t_Index_struct);
	}

	return true;
}

bool SPBattleLoaderLocal::WriteFileLocal(const TCHAR* pszDesFileName)
{
	if (pszDesFileName == NULL)
	{
		return false;
	}
	t_File_Header fileHeader;
	memset(&fileHeader, 0, sizeof(fileHeader));
	fileHeader.uTotalsize = m_IndexOffset + m_DataOffset;
	fileHeader.uIndexStartOffset = sizeof(fileHeader);
	fileHeader.uDataStartOffset	 = sizeof(fileHeader) + m_IndexOffset;
	fileHeader.uIndexCount		 = m_IndexOffset / sizeof(t_Index_struct);

	HANDLE hFile = CreateFile(pszDesFileName, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL); 
	if (hFile == INVALID_HANDLE_VALUE)
	{
		return false;
	}
	DWORD dwWrited = 0;
	WriteFile(hFile, &fileHeader, sizeof(fileHeader), &dwWrited, NULL);
	WriteFile(hFile, m_pIndex, m_IndexOffset, &dwWrited, NULL);
	WriteFile(hFile, m_pData, m_DataOffset, &dwWrited, NULL);

	CloseHandle(hFile);
	return true;
}


//	write SPMonsterAttack
bool SPBattleLoaderLocal::WriteSPMonsterAttackToBuffer(BYTE *pBuffer, unsigned int ubufsize, 
													   vector< SPMonsterAttack >& vecMonsterAttack, 
													   unsigned int &uCurDataSize)
{
	unsigned int uTempOffset = 0;

	if (pBuffer == NULL || ubufsize == 0)
	{
		return false;
	}
	// write attack type
	if (pBuffer + sizeof(BYTE) > pBuffer + ubufsize)	
		return false;	
	BYTE byType = 3;
	memcpy(pBuffer + uTempOffset, &byType, sizeof(byType));
	uTempOffset = uTempOffset + sizeof(byType);

	size_t size = vecMonsterAttack.size();
	if (pBuffer + uTempOffset + sizeof(size_t) > pBuffer + ubufsize)
		return false;
	memcpy(pBuffer + uTempOffset, &size, sizeof(size));
	uTempOffset = uTempOffset + sizeof(size);

	for (size_t i = 0; i < size; ++i)
	{
		SPMonsterAttack matk = vecMonsterAttack.at(i);
		unsigned int usize = 0;
		if (!WriteSPAttackToBuffer(pBuffer + uTempOffset, ubufsize - uTempOffset, &matk, usize))
			return false;
		uTempOffset = uTempOffset + usize;
	}
	uCurDataSize = uTempOffset;
	return true;
}
bool SPBattleLoaderLocal::ReadSPMonsterAttackToMap(BYTE *pBuffer, unsigned int ubufsize, unsigned int uiClassID)
{
	if (pBuffer == NULL)
	{
		return false;
	}

	SPBattleCluster *pInstance = SPBattleCluster::GetInstance();
	if (pInstance == NULL)
	{
		return false;
	}

	BYTE byType = *((BYTE*)pBuffer);
	pBuffer = pBuffer + sizeof(BYTE);

	size_t size = *((size_t*)pBuffer);
	pBuffer = pBuffer + sizeof(size);

	for (size_t i = 0; i < size; ++i)
	{
		SPMonsterAttack matk;
		unsigned int usize = 0;
		if (!ReadSpAttackToMap(pBuffer, ubufsize, &matk, usize))
		{
			return false;
		}
		pBuffer = pBuffer + usize;
		pInstance->SetAttack(matk, uiClassID);
	}
	return true;
}
	// write SPMonsterBeAttacked
bool SPBattleLoaderLocal::WriteSPMonsterBeAttackedToBuffer(BYTE *pBuffer, unsigned int ubufsize, 
		vector< SPMonsterBeAttacked >& vecMonsterAttack, unsigned int &uCurDataSize)
{
	unsigned int uTempOffset = 0;

	if (pBuffer == NULL || ubufsize == 0)
	{
		return false;
	}
	// write attack type
	if (pBuffer + sizeof(BYTE) > pBuffer + ubufsize)	
		return false;	
	BYTE byType = 4;
	memcpy(pBuffer + uTempOffset, &byType, sizeof(byType));
	uTempOffset = uTempOffset + sizeof(byType);

	size_t size = vecMonsterAttack.size();
	if (pBuffer + uTempOffset + sizeof(size_t) > pBuffer + ubufsize)
		return false;
	memcpy(pBuffer + uTempOffset, &size, sizeof(size));
	uTempOffset = uTempOffset + sizeof(size);

	for (size_t i = 0; i < size; ++i)
	{
		SPMonsterBeAttacked tempbatk = vecMonsterAttack.at(i);

		t_m_Be_Attacked mbAttacked;
		memset(&mbAttacked, 0, sizeof(mbAttacked));
		mbAttacked.m_fAccumulateTime	= tempbatk.m_fAccumulateTime;
		mbAttacked.m_nTotalFrame		= tempbatk.m_nTotalFrame;
		mbAttacked.m_nMonsterSizeIndex	= tempbatk.m_nMonsterSizeIndex;
		mbAttacked.m_uiAniIndex			= tempbatk.m_uiAniIndex;
		mbAttacked.m_nVecSize			= tempbatk.m_BeAttackInfo.size();
		if (pBuffer + uTempOffset + sizeof(mbAttacked) > pBuffer + ubufsize)
			return false;
		memcpy(pBuffer + uTempOffset, &mbAttacked, sizeof(mbAttacked));
		uTempOffset = uTempOffset + sizeof(mbAttacked);

		for (size_t j = 0; j < mbAttacked.m_nVecSize; ++j)
		{
			APCBEATTACKEDINFO ainfo = tempbatk.m_BeAttackInfo.at(j);
			if (pBuffer + uTempOffset + sizeof(ainfo) > pBuffer + ubufsize)
				return false;
			memcpy(pBuffer + uTempOffset, &ainfo, sizeof(ainfo));
			uTempOffset = uTempOffset + sizeof(ainfo);
		}
	}
	uCurDataSize = uTempOffset;
	return true;
}
bool SPBattleLoaderLocal::ReadSPMonsterBeAttackedToMap(BYTE *pBuffer, unsigned int ubufsize, unsigned int uiClassID)
{
	if (pBuffer == NULL)
	{
		return false;
	}
	SPBattleCluster *pInstance = SPBattleCluster::GetInstance();
	if (pInstance == NULL)
	{
		return false;
	}
	BYTE byType = *((BYTE *)pBuffer);
	pBuffer = pBuffer + sizeof(BYTE);

	size_t size = *((size_t*)pBuffer);
	pBuffer = pBuffer + sizeof(size_t);
	for (size_t i = 0; i < size; ++i)
	{
		SPMonsterBeAttacked Mbeattacked;
		t_m_Be_Attacked mbatk = *((t_m_Be_Attacked*)pBuffer);
		pBuffer = pBuffer + sizeof(t_m_Be_Attacked);
		Mbeattacked.m_fAccumulateTime	= mbatk.m_fAccumulateTime;
		Mbeattacked.m_nMonsterSizeIndex = mbatk.m_nMonsterSizeIndex;
		Mbeattacked.m_nTotalFrame		= mbatk.m_nTotalFrame;
		Mbeattacked.m_uiAniIndex		= mbatk.m_uiAniIndex;
		for (size_t j = 0; j < mbatk.m_nVecSize; ++j)
		{
			APCBEATTACKEDINFO info = *((APCBEATTACKEDINFO *)pBuffer);
			pBuffer = pBuffer + sizeof(info);
			Mbeattacked.m_BeAttackInfo.push_back(info);
		}	
		pInstance->SetAttack(Mbeattacked, uiClassID); 
	}
	return true;
}
bool SPBattleLoaderLocal::WriteCharacterAttackToBuffer(BYTE *pBuffer, unsigned int ubufsize, 
													   SPCharacterAttack *pAttackInfo, unsigned int &uCurDataSize)
{
	unsigned int uTempOffset = 0;

	if (pBuffer == NULL || ubufsize == 0 || pAttackInfo == NULL)
	{
		return false;
	}
	// write attack type
	if (pBuffer + sizeof(BYTE) > pBuffer + ubufsize)
	{
		return false;
	}
	BYTE byType = 1;
	memcpy(pBuffer + uTempOffset, &byType, sizeof(byType));
	uTempOffset = uTempOffset + sizeof(byType);

	unsigned int usize = 0;
	if (!WriteSPAttackToBuffer(pBuffer + uTempOffset, ubufsize - uTempOffset, pAttackInfo, usize))
	{
		return false;
	}
	uCurDataSize = uTempOffset + usize;
	return true;
}	
bool SPBattleLoaderLocal::ReadCharacterAttackToMap(BYTE *pBuffer, unsigned int ubufsize, unsigned int uiAniIndex)
{
	if (pBuffer == NULL)
		return false;
	BYTE byType = *((BYTE *)pBuffer);

	SPCharacterAttack AttackInfo;
	unsigned int usize = 0;
	if (!ReadSpAttackToMap(pBuffer + sizeof(BYTE), ubufsize - sizeof(BYTE), &AttackInfo, usize))
		return false;

	SPBattleCluster *pInstance = SPBattleCluster::GetInstance();
	if (pInstance == NULL)
	{
		return false;
	}
	pInstance->SetAttack(uiAniIndex, AttackInfo);
	return true;
}

//	write SPCharacterBeAttacked
bool SPBattleLoaderLocal::WriteSPCharacterBeAttackedToBuffer(BYTE *pBuffer, unsigned int ubufsize,
		SPCharacterBeAttacked *pCBAtk, unsigned int &uCurDataSize)
{
	unsigned int uTempOffset = 0;

	if (pBuffer == NULL || ubufsize == 0 || pCBAtk == NULL)
	{
		return false;
	}
	// write attack type
	if (pBuffer + uTempOffset + sizeof(BYTE) > pBuffer + ubufsize)	
		return false;	
	BYTE byType = 2;
	memcpy(pBuffer + uTempOffset, &byType, sizeof(byType));
	uTempOffset = uTempOffset + sizeof(byType);
	
	t_c_Be_Attacked cbattack;
	memset(&cbattack, 0, sizeof(cbattack));
	cbattack.m_fAccumulateTime	= pCBAtk->m_fAccumulateTime;
	cbattack.m_nTotalFrame		= pCBAtk->m_nTotalFrame;
	cbattack.m_uiAniIndex		= pCBAtk->m_uiAniIndex;
	cbattack.m_nVecSize			= pCBAtk->m_BeAttackInfo.size();
	if (pBuffer + uTempOffset + sizeof(cbattack) > pBuffer + ubufsize)
		return false;
	memcpy(pBuffer + uTempOffset, &cbattack, sizeof(cbattack));
	uTempOffset = uTempOffset + sizeof(cbattack);	

	for (size_t i = 0; i < cbattack.m_nVecSize; ++i)
	{
		APCBEATTACKEDINFO abinfo = pCBAtk->m_BeAttackInfo.at(i);
		if (pBuffer + uTempOffset + sizeof(abinfo) > pBuffer + ubufsize)
		{
			return false;
		}
		memcpy(pBuffer + uTempOffset, &abinfo, sizeof(abinfo));
		uTempOffset = uTempOffset + sizeof(abinfo);
	}
	uCurDataSize = uTempOffset;
	return true;
}
bool SPBattleLoaderLocal::ReadSPCharacterBeAttackedToMap(BYTE *pBuffer, unsigned int ubufsize, unsigned int uiAniIndex)
{
	if (pBuffer == NULL)
	{
		return false;
	}
	BYTE byType = *((BYTE*)pBuffer);
	pBuffer = pBuffer + sizeof(BYTE);
	t_c_Be_Attacked cBeAttacked = *((t_c_Be_Attacked*)pBuffer);
	pBuffer = pBuffer + sizeof(t_c_Be_Attacked);

	SPCharacterBeAttacked cbatked;
	cbatked.m_fAccumulateTime	= cBeAttacked.m_fAccumulateTime;
	cbatked.m_nTotalFrame		= cBeAttacked.m_nTotalFrame;
	cbatked.m_uiAniIndex		= cBeAttacked.m_uiAniIndex;
	for (size_t i = 0; i < cBeAttacked.m_nVecSize; ++i)
	{
		APCBEATTACKEDINFO info = *((APCBEATTACKEDINFO*)pBuffer);
		cbatked.m_BeAttackInfo.push_back(info);
		pBuffer = pBuffer + sizeof(APCBEATTACKEDINFO);
	}
	SPBattleCluster *pInstance = SPBattleCluster::GetInstance();
	if (pInstance == NULL)
	{
		return false;
	}
	pInstance->SetAttack(uiAniIndex, cbatked);
	return true;
}
bool SPBattleLoaderLocal::WriteSPAttackToBuffer(BYTE *pBuffer, unsigned int ubufsize, SPAttack *pAttackInfo, unsigned int &uCurDataSize)
{
	unsigned int uTempOffset = 0;

	if (pBuffer == NULL || ubufsize == 0 || pAttackInfo == NULL)
	{
		return false;
	}
	t_c_Attack atkinfo;
	memset(&atkinfo, 0, sizeof(atkinfo));
	atkinfo.m_fAccumulateTime	= pAttackInfo->m_fAccumulateTime;
	atkinfo.m_fCallTickTime		= pAttackInfo->m_fCallTickTime;
	atkinfo.m_iAttackType		= pAttackInfo->m_iAttackType;
	atkinfo.m_nAttackPointNum	= pAttackInfo->m_nAttackPointNum;
	atkinfo.m_uiAniIndex		= pAttackInfo->m_uiAniIndex;
	atkinfo.m_nVecSize			= pAttackInfo->m_AttackInfo.size();

	if (pBuffer + uTempOffset + sizeof(atkinfo) > pBuffer + ubufsize)
		return false;
	memcpy(pBuffer + uTempOffset, &atkinfo, sizeof(atkinfo));
	uTempOffset = uTempOffset + sizeof(atkinfo);

	for (size_t i = 0; i < pAttackInfo->m_AttackInfo.size(); ++i)
	{
		ATTACKINFO ati = pAttackInfo->m_AttackInfo.at(i);

		if (pBuffer + uTempOffset + sizeof(ati) > pBuffer + ubufsize)
			return false;
		memcpy(pBuffer + uTempOffset, &ati, sizeof(ati));
		uTempOffset = uTempOffset + sizeof(ati);
	}
	uCurDataSize = uTempOffset;
	return true;
}
bool SPBattleLoaderLocal::ReadSpAttackToMap(BYTE *pBuffer, unsigned int ubufsize, SPAttack *pAttackInfo, unsigned int& udatasize)
{
	if (pBuffer == NULL)
	{
		return false;
	}
	udatasize = 0;
	t_c_Attack atkinfo = *((t_c_Attack*)pBuffer);
	pAttackInfo->m_fAccumulateTime	= atkinfo.m_fAccumulateTime;
	pAttackInfo->m_fCallTickTime	= atkinfo.m_fCallTickTime;
	pAttackInfo->m_iAttackType		= atkinfo.m_iAttackType;
	pAttackInfo->m_nAttackPointNum	= atkinfo.m_nAttackPointNum;
	pAttackInfo->m_uiAniIndex		= atkinfo.m_uiAniIndex;
	udatasize = udatasize + sizeof(atkinfo);

	pBuffer = pBuffer + sizeof(atkinfo);
	for (size_t i = 0; i < atkinfo.m_nVecSize; ++i)
	{
		ATTACKINFO ainfo = *((ATTACKINFO*)pBuffer);
		pAttackInfo->m_AttackInfo.push_back(ainfo);
		pBuffer = pBuffer + sizeof(ainfo);
		udatasize = udatasize + sizeof(ainfo);
	}
	return true;
}