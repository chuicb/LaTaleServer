#pragma once

class CPC;
typedef struct _Marriage_Info
{
	UINT32  uMarriageID;		//	结婚在系统里面的编号
	CHARID  charID;				//	伴侣ID
	char    szName[LEN_NAME];	//	伴侣的姓名
	UINT8	classID;			//	伴侣职业
	int     nLevel;				//	伴侣等级

	INT32   uMarriageNo;		//	结婚证编号
	__int64 iConsanguinityPoint;	//	亲密度
    time_t  timeMarriage;		//	结婚的时间
}t_Marriage_Info;

class CMarriageInfo
{
public:
	CMarriageInfo(void);
	~CMarriageInfo(void);
public:	//	结婚信息初始化
	void  Reset();
	CPC* GetParent();
	void SetParent(CPC* pPC);
	void Clear();
private:
	CPC* m_pParent;
public:		//	结婚状态查询相关
	bool IsMarried();
	void SetMarried(bool bIsMarried);
private:	//	结婚状态查询相关
	bool m_byIsMarried;

public:	//	结婚信息相关	
	void SetMarriageInfo(t_Marriage_Info& info);
	t_Marriage_Info& GetMarriageInfo();
private:
	t_Marriage_Info	m_MarriageInfo;	//	结婚的信息

public:		//	求婚相关
	CHARID  GetCharIDForBeg();
	void	SetCharIDForBeg(CHARID charID);
private:	//	求婚相关
	CHARID   m_charIDForBeg;	//	求婚的对象

public:		//	离婚相关

private:	//	离婚相关
	
};
