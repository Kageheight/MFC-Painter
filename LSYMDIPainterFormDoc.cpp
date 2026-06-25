// LSYMDIPainterFormDoc.cpp: 구현 파일
//

#include "pch.h"
#include "LSYMDIPainter.h"
#include "LSYMDIPainterFormDoc.h"


// LSYMDIPainterFormDoc

IMPLEMENT_DYNCREATE(LSYMDIPainterFormDoc, CDocument)

LSYMDIPainterFormDoc::LSYMDIPainterFormDoc()
{
}

BOOL LSYMDIPainterFormDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	return TRUE;
}

LSYMDIPainterFormDoc::~LSYMDIPainterFormDoc()
{
}


BEGIN_MESSAGE_MAP(LSYMDIPainterFormDoc, CDocument)
END_MESSAGE_MAP()


// LSYMDIPainterFormDoc 진단

#ifdef _DEBUG
void LSYMDIPainterFormDoc::AssertValid() const
{
	CDocument::AssertValid();
}

#ifndef _WIN32_WCE
void LSYMDIPainterFormDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif
#endif //_DEBUG

#ifndef _WIN32_WCE
// LSYMDIPainterFormDoc serialization

void LSYMDIPainterFormDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 여기에 저장 코드를 추가합니다.
	}
	else
	{
		// TODO: 여기에 로딩 코드를 추가합니다.
	}
}
#endif


// LSYMDIPainterFormDoc 명령
