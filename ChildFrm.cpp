
// ChildFrm.cpp: CChildFrame 클래스의 구현
//

#include "pch.h"
#include "framework.h"
#include "LSYMDIPainter.h"
#include "LSYMDIPainterView.h"
#include "ChildFrm.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CChildFrame

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
	ON_WM_CLOSE()
	ON_WM_NCLBUTTONDOWN()
	ON_WM_SYSCOMMAND()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_MOVE()
END_MESSAGE_MAP()

// CChildFrame 생성/소멸

CChildFrame::CChildFrame() noexcept:
	m_strTitle(*new CString)
{
	// TODO: 여기에 멤버 초기화 코드를 추가합니다.
}

CChildFrame::~CChildFrame()
{
	delete& m_strTitle;
}


BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서 Window 클래스 또는 스타일을 수정합니다.
	if( !CMDIChildWnd::PreCreateWindow(cs) )
		return FALSE;

	cs.style &= ~(int32_t)FWS_ADDTOTITLE;

	return TRUE;
}

// CChildFrame 진단

#ifdef _DEBUG
void CChildFrame::AssertValid() const
{
	CMDIChildWnd::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWnd::Dump(dc);
}
#endif //_DEBUG

// CChildFrame 메시지 처리기



void CChildFrame::OnClose()
{
	int32_t i32FileNewMsgboxRes, i32ViewIndex;
	CLSYMDIPainterView* pViewTemp = nullptr;
	CString strMsgboxTitle, strTemp;
	bool bCloseSuccess, bModified, bFileSaved;

	do
	{
		bCloseSuccess = true;
		pViewTemp = (CLSYMDIPainterView*)GetActiveView();

		if(!pViewTemp)
		{
			bCloseSuccess = false;
			break;
		}

		CMainFrame* pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		pViewTemp->GetFileName(strTemp);
		pViewTemp->GetModified(bModified);
		pViewTemp->GetWindowIndex(i32ViewIndex);

		strMsgboxTitle = _T("Save ") + strTemp;
		 
		if(bModified == true)
		{
			i32FileNewMsgboxRes = MessageBox(L"There is an unsaved document. Do you want to save it?", strMsgboxTitle, MB_YESNOCANCEL);

			if(i32FileNewMsgboxRes == IDYES)
			{
				pViewTemp->OnFileSave();
				pViewTemp->GetFileSaved(bFileSaved);

				if(bFileSaved == false)
					bCloseSuccess = false;
			}
			else if(i32FileNewMsgboxRes == IDCANCEL)
				bCloseSuccess = false;
		}

		pMfTemp->OnChildFrameClosed(bCloseSuccess);

		if(bCloseSuccess == true)
			pMfTemp->DeleteViewData(i32ViewIndex);
	}
	while(false);

	if(bCloseSuccess == true)
		CMDIChildWnd::OnClose();
}


void CChildFrame::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	CLSYMDIPainterView* pViewTemp = nullptr;
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pViewTemp = (CLSYMDIPainterView*)GetActiveView();

		if(!pViewTemp)
			break;
		
		pViewTemp->RedrawWindow();
	}
	while(false);
	
	CMDIChildWnd::OnNcLButtonDown(nHitTest, point);
}


void CChildFrame::OnSysCommand(UINT nID, LPARAM lParam)
{
	CMainFrame* pMfTemp = nullptr;
	bool bPrevMaximized, bMaximized;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		if(nID == SC_MAXIMIZE)
		{
			SetWindowTextW(L"");
			pMfTemp->SetMaximized(true, false);
			pMfTemp->UpdateChildFrameTitle();
		}
		else if(nID == SC_RESTORE)
		{	
			pMfTemp->GetMaximized(bMaximized, bPrevMaximized);

			if(bMaximized == true)
			{
				SetWindowTextW(m_strTitle);
				pMfTemp->SetMaximized(false, bMaximized);
			}
			else //case minimized
			{
				if(bPrevMaximized == true)
				{
					SetWindowTextW(L"");
					pMfTemp->SetMaximized(true, bMaximized);
				}
				else
				{
					SetWindowTextW(m_strTitle);
					pMfTemp->SetMaximized(false, bMaximized);
				}
			}
			
			pMfTemp->UpdateChildFrameTitle();
		}
		else if(nID == SC_MINIMIZE)
		{
			pMfTemp->GetMaximized(bMaximized, bPrevMaximized);
			SetWindowTextW(m_strTitle);
			pMfTemp->SetMaximized(false, bMaximized);
			pMfTemp->UpdateChildFrameTitle();
		}
	}
	while(false);

	CMDIChildWnd::OnSysCommand(nID, lParam);
}

bool CChildFrame::SetTitle(CString& strNewTitle)
{
	bool bReturn = false;

	do
	{
		m_strTitle = strNewTitle;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CChildFrame::GetTitle(CString& strTitle)
{
	bool bReturn = false;

	do
	{
		strTitle = m_strTitle;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CChildFrame::UpdateTitle(bool bMaximized)
{
	bool bReturn = false;

	do
	{
		if(bMaximized == true)
			SetWindowText(L"");
		else
			SetWindowText(m_strTitle);

		bReturn = true;
	}
	while(false);

	return bReturn;
}



void CChildFrame::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{
	CString strTemp;
	CMainFrame* pMfTemp = nullptr;

	do
	{
		if(nHitTest == HTCAPTION)
		{
			GetWindowText(strTemp);

			pMfTemp = (CMainFrame*)AfxGetMainWnd();

			if(!pMfTemp)
				break;

			if(strTemp.GetLength() == 0)
			{
				SetWindowText(m_strTitle);
				pMfTemp->SetMaximized(false, true);
			}
			else
			{
				SetWindowText(L"");
				pMfTemp->SetMaximized(true, false);
			}

			pMfTemp->UpdateChildFrameTitle();
		}
	}
	while(false);

	CMDIChildWnd::OnNcLButtonDblClk(nHitTest, point);
}


void CChildFrame::OnMove(int x, int y)
{
	CMDIChildWnd::OnMove(x, y);
	CMainFrame* pMfTemp = nullptr;
	LSYMDIPainterFormView* pFormView = nullptr;
	
	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		pFormView = (LSYMDIPainterFormView*)pMfTemp->GetFormView();

		if(pFormView)
			pFormView->RedrawScrollbar(false);
	}
	while(false);
}


BOOL CChildFrame::PreTranslateMessage(MSG* pMsg)
{
	CMainFrame* pMfTemp = nullptr;
	CLSYMDIPainterView* pViewTemp = nullptr;
	bool bModified;

	do
	{
		if(pMsg->message == WM_NCLBUTTONDOWN)
		{
			pMfTemp = (CMainFrame*)(AfxGetMainWnd());
			pViewTemp = (CLSYMDIPainterView*)GetActiveView();

			if(!pMfTemp || !pViewTemp)
				break;

			pViewTemp->GetModified(bModified);
			pMfTemp->SendMessageW(WM_UPDATE_TOOLBAR, (WPARAM)bModified);
		}
	}
	while(false);

	return CMDIChildWnd::PreTranslateMessage(pMsg);
}
