// HistogramCtrl.h : header file
//

#ifndef __HISTOGRAMCTRL_H__
#define __HISTOGRAMCTRL_H__

#define SPIKE_WIDTH		4				// spike 폭
#define SPIKE_GAP		2				// spike간의 간격


/////////////////////////////////////////////////////////////////////////////
// CHistogramCtrl window

class CHistogramCtrl : public CWnd
{
// Construction
public:
	CHistogramCtrl();
  UINT m_nVertical;

// Attributes
public:
	UINT SetPos(UINT nPos);
	void SetRange(UINT nLower, UINT nUpper);
	void InvalidateCtrl();
	void DrawSpike();
	void ClearAll();

	void SetSpikeWidth(int nWidth){m_nSpikeWidth = nWidth;}
	void SetSpikeGap(int nGap){m_nSpikeGap = nGap;}
	
	void SetDrawScale(bool bEnable = true){m_bDrawScale = bEnable;}

	// Operations
public:
	void StepIt();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHistogramCtrl)
	public:
	virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CHistogramCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CHistogramCtrl)
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	UINT    m_nLower;		// lower bounds
	UINT    m_nUpper;		// upper bounds
	UINT    m_nPos;			// current position within bounds

	int		m_nSpikeWidth;	// spike 폭
	int		m_nSpikeGap;	// spike 간의 간격
	bool	m_bDrawScale;	// scale 표시 여부

	CDC      m_MemDC;
	CBitmap  m_Bitmap;
};

/////////////////////////////////////////////////////////////////////////////
#endif


/*
 *	
	In your dialog box, you must create the control as static control (use "picture" from control toolbar). You must set the properties to 

		Type: Rectangle, and 
		Color: black. (I think black background looks better) 

	Don't worry about the height, width and border, the control will ajust itself 



	CRect rect;

	GetDlgItem(IDC_STATIC_HISTOGRAM)->GetWindowRect(rect);
	ScreenToClient(rect);
	m_ctrlHistogram.Create(WS_VISIBLE | WS_CHILD,rect,this,100);
	m_ctrlHistogram.SetRange(0,100);

	// SetTimer() & KillTimer()

	OnTimer()
	{
		m_ctrlHistogram.SetPos(randValue);
	}



 */