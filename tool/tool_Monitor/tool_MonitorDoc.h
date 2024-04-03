// tool_MonitorDoc.h : Ctool_MonitorDoc 클래스의 인터페이스
//


#pragma once

class Ctool_MonitorDoc : public CDocument
{
protected: // serialization에서만 만들어집니다.
	Ctool_MonitorDoc();
	DECLARE_DYNCREATE(Ctool_MonitorDoc)

// 특성
public:

// 작업
public:

// 재정의
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// 구현
public:
	virtual ~Ctool_MonitorDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 메시지 맵 함수를 생성했습니다.
protected:
	DECLARE_MESSAGE_MAP()
};


