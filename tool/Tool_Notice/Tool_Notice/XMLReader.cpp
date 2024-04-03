#include "StdAfx.h"
#include "XMLReader.h"

CXMLReader::CXMLReader(void) : m_nCount(0),m_pTree(NULL)
{
}

CXMLReader::~CXMLReader(void)
{
	CoUninitialize();
}


bool CXMLReader::Init(CTreeCtrl* pTree)
{
	HRESULT hr;

	hr = CoInitialize(NULL);
	if(!SUCCEEDED(hr))
		return false;

	hr = CoCreateInstance (MSXML::CLSID_DOMDocument, NULL, CLSCTX_INPROC_SERVER | CLSCTX_LOCAL_SERVER, MSXML::IID_IXMLDOMDocument, (LPVOID *)&pDoc);
	if(!pDoc)
	{
		return false;
	}

	pDoc->put_async(VARIANT_FALSE);

	m_pTree = pTree;

	return true;
}

void CXMLReader::Exit()
{
}

bool CXMLReader::Load(CString sFile, HTREEITEM ht)
{
	BSTR	bstr = NULL;
	bstr 	= sFile.AllocSysString();

	HRESULT hr;
	hr = pDoc->load (bstr);

	if(!hr)
	{
		long line, linePos;
		BSTR reason = NULL;

		pDoc->get_parseError(&pParsingErr);

		pParsingErr->get_line(&line);
		pParsingErr->get_linepos(&linePos);
		pParsingErr->get_reason(&reason);
		pParsingErr->get_errorCode(&hr);

		SysFreeString(reason);
	}
	else
	{
		// Retrieve a pointer to an IXMLElement interface.
		hr = pDoc->get_documentElement(&element);
		if (FAILED(hr)) return false;

		m_nCount = MakeTree(element,ht);
	}

	return true;
}


int CXMLReader::MakeTree(MSXML::IXMLDOMElement *node)
{
	MSXML::IXMLDOMNodeList	*childs    = NULL; 
	MSXML::IXMLDOMNode		*childnode = NULL;

	BSTR        s = NULL;
	long        i;

	node->get_nodeTypeString(&s);

	int result = 1;

	if(!wcscmp(s,L"element"))
	{
		node->get_nodeName(&s);
		TRACE("%s\n",CString(s));
	} 
	else if(!wcscmp(s,L"text"))
	{
		node->get_text(&s);
		TRACE("%s\n",CString(s));
	} 
	else 
	{
		// Note: There are more node types than this.
		// Correctly displaying all nodes types is left
		// as an exercise for the reader.
		node->get_nodeName(&s);
		TRACE("%s\n",CString(s));
	}

	if(node->hasChildNodes())
	{
		node->get_childNodes(&childs);
		for(i=0;i<childs->Getlength();i++)
		{
			childs->get_item(i,&childnode);
			result += MakeTree((MSXML::IXMLDOMElement *)childnode);
		}
	}
	return result;
}



int CXMLReader::MakeTree(MSXML::IXMLDOMElement *node, HTREEITEM ht)
{
	MSXML::IXMLDOMNodeList	*childs    = NULL; 
	MSXML::IXMLDOMNode		*childnode = NULL;

	BSTR        s = NULL;
	long        i;
	HTREEITEM	ht2 = NULL;

	node->get_nodeTypeString(&s);

	int result = 1;

	if(!wcscmp(s,L"element"))
	{
		node->get_nodeName(&s);

		//if (CString(s).CompareNoCase("IDC") == 0)
		//{
		//	ht2 = ht;
		//}
		//else if (CString(s).CompareNoCase("World") == 0)
		//{
		//	ht2 = ht;
		//}
		//else
			ht2 = m_pTree->InsertItem(CString(s),1,1,ht,TVI_LAST);	


	} 
	else if(!wcscmp(s,L"text"))
	{
		node->get_text(&s);
		ht2 = m_pTree->InsertItem(CString(s),2,2,ht,TVI_LAST);	
	} 
	else 
	{
		// Note: There are more node types than this.
		// Correctly displaying all nodes types is left
		// as an exercise for the reader.
		node->get_nodeName(&s);
		ht2 = m_pTree->InsertItem(CString(s),3,3,ht,TVI_LAST);	
	}

	if(node->hasChildNodes())
	{
		node->get_childNodes(&childs);
		for(i=0;i<childs->Getlength();i++)
		{
			childs->get_item(i,&childnode);
			result += MakeTree((MSXML::IXMLDOMElement *)childnode,ht2);
		}
	}
	return result;
}

// Declare variables.
IXMLDOMDocument*      pPlaylist;
IXMLDOMElement*       pXMLElement;
IXMLDOMNamedNodeMap*  pXMLNamedNodeMap;
IXMLDOMNodeList*      pXMLNodeList;
IXMLDOMNode*          pXMLAttNode;
IXMLDOMNode*          pXMLNode;

HRESULT               hr;
CComBSTR              bstrName;
CComVariant           varValue;
CComVariant           varNodeValue;
long                  lCount;
VARIANT_BOOL          bIsSuccessful;

void test()
{
	// Retrieve all nodes with the node name "media".
	bstrName = "media";
	hr = pXMLElement->getElementsByTagName(bstrName, &pXMLNodeList);
	if (FAILED(hr)) return;

	// Retrieve total number of nodes in the list.
	hr = pXMLNodeList->get_length(&lCount);
	if (FAILED(hr)) return;

	// Iterate through the node list and display 
	// the node value of every attribute
	// for every node in the list.
	for (int i = 0; i < lCount; i++)
	{
		hr = pXMLNodeList->get_item(i, &pXMLNode);
		if (FAILED(hr)) return;
		hr = pXMLNode->get_attributes(&pXMLNamedNodeMap);
		if (FAILED(hr)) return;
		hr = pXMLNamedNodeMap->get_item(0, &pXMLAttNode);
		if (FAILED(hr)) return;
		hr = pXMLAttNode->get_nodeValue(&varNodeValue);
		if (FAILED(hr)) return;

		// Release temporary COM objects.
		pXMLNode->Release();
		pXMLNamedNodeMap->Release();
		pXMLAttNode->Release();
	}
}
