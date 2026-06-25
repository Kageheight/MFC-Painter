// ChildFrmForm.cpp: 구현 파일
//

#include "pch.h"
#include "LSYMDIPainter.h"
#include "ChildFrmForm.h"
#include "LSYMDIPainterFormView.h"


// ChildFrmForm

IMPLEMENT_DYNCREATE(ChildFrmForm, CMDIChildWnd)

ChildFrmForm::ChildFrmForm():
	m_strName(*new CString)
{
}

ChildFrmForm::~ChildFrmForm()
{
	delete& m_strName;
}


BEGIN_MESSAGE_MAP(ChildFrmForm, CMDIChildWnd)
	ON_WM_NCLBUTTONDOWN()
	ON_WM_SYSCOMMAND()
	ON_WM_NCLBUTTONDBLCLK()
	ON_WM_NCLBUTTONUP()
END_MESSAGE_MAP()


// ChildFrmForm 메시지 처리기


void ChildFrmForm::OnNcLButtonDown(UINT nHitTest, CPoint point)
{
	LSYMDIPainterFormView* pViewTemp = nullptr;

	do
	{
		if(nHitTest == HTCAPTION)
		{
			pViewTemp = (LSYMDIPainterFormView*)GetActiveView();

			if(!pViewTemp)
				break;

			pViewTemp->RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
			pViewTemp->RedrawScrollbar(false);
			RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
		}
	}
	while(false);

	CMDIChildWnd::OnNcLButtonDown(nHitTest, point);
}


void ChildFrmForm::OnSysCommand(UINT nID, LPARAM lParam)
{
	CMainFrame* pMfTemp = nullptr;
	LSYMDIPainterFormView* pFormViewTemp = nullptr;
	bool bMaximized, bPrevMaximized;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();
		pFormViewTemp = (LSYMDIPainterFormView*)GetActiveView();

		if(!pMfTemp || !pFormViewTemp)
			break;

		if(nID == SC_MAXIMIZE)
		{
			SetWindowTextW(L"");
			pMfTemp->SetMaximized(true, false);
			pMfTemp->UpdateChildFrameTitle();
			pFormViewTemp->SetScrollPos(SB_HORZ, 0);
			pFormViewTemp->SetScrollPos(SB_VERT, 0);
			pFormViewTemp->RelocateTable(false);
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
			pFormViewTemp->RelocateTable(false);
			pFormViewTemp->RedrawScrollbar(false);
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


bool ChildFrmForm::SetTitle(CString& strName)
{
	bool bReturn = false;

	do
	{
		m_strName = strName;
		bReturn = true;
	}
	while(false);

	return bReturn;
}


bool ChildFrmForm::UpdateTitle(bool bMaximized)
{
	bool bReturn = false;

	do
	{
		if(bMaximized == true)
			SetWindowText(L"");
		else
			SetWindowText(m_strName);

		bReturn = true;
	}
	while(false);

	return bReturn;
}


BOOL ChildFrmForm::PreCreateWindow(CREATESTRUCT& cs)
{
	do
	{
		cs.lpszClass = AfxRegisterWndClass(0, NULL, NULL, AfxGetApp()->LoadIcon(IDR_MAINFRAME));

		ASSERT(cs.lpszClass);

		cs.style &= ~(int32_t)FWS_ADDTOTITLE;
	}
	while(false);

	return CMDIChildWnd::PreCreateWindow(cs);
}


void ChildFrmForm::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
{
	CString strTemp;
	CMainFrame* pMfTemp = nullptr;

	do
	{
		GetWindowText(strTemp);

		if(nHitTest == HTCAPTION)
		{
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


void ChildFrmForm::OnNcLButtonUp(UINT nHitTest, CPoint point)
{
	

	CMDIChildWnd::OnNcLButtonUp(nHitTest, point);
}
