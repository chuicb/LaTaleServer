#pragma once

#import "MSXML.DLL" named_guids

class CXMLReader
{
public:
	CXMLReader(void);
public:
	~CXMLReader(void);


	bool Init(CTreeCtrl* pTree);
	void Exit();
	bool Load(CString sFile, HTREEITEM ht);

	int MakeTree(MSXML::IXMLDOMElement *node);
	int MakeTree(MSXML::IXMLDOMElement *node, HTREEITEM ht);

private:
	MSXML::IXMLDOMDocument		*pDoc       ;
	MSXML::IXMLDOMParseError	*pParsingErr;
	MSXML::IXMLDOMElement		*element    ;
	MSXML::IXMLDOMNodeList		*childs     ; 

	int m_nCount;
	CTreeCtrl*	m_pTree;
};
