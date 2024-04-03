// test_ListCtrl_1Doc.h : Ctest_ListCtrl_1Doc 클래스의 인터페이스
//


#pragma once

class Ctest_ListCtrl_1Doc : public CDocument
{
protected: // serialization에서만 만들어집니다.
	Ctest_ListCtrl_1Doc();
	DECLARE_DYNCREATE(Ctest_ListCtrl_1Doc)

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
	virtual ~Ctest_ListCtrl_1Doc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 메시지 맵 함수를 생성했습니다.
protected:
	DECLARE_MESSAGE_MAP()
};


