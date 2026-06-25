
// MainFrm.cpp: CMainFrame 클래스의 구현
//

#include "pch.h"
#include "framework.h"
#include "LSYMDIPainter.h"
#include "MainFrm.h"

#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CMainFrame

IMPLEMENT_DYNAMIC(CMainFrame, CMDIFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CMDIFrameWnd)
	ON_WM_CREATE()
	ON_MESSAGE(WM_UPDATE_TOOLBAR, OnUpdateToolBar)
	ON_MESSAGE(WM_UPDATE_COMBOBOX_THICKNESS, OnUpdateComboboxThickness)
	ON_MESSAGE(WM_UPDATE_COMBOBOX_COLOR, OnUpdateComboboxColor)
	ON_WM_CLOSE()
	ON_COMMAND(ID_FILE_NEW, &CMainFrame::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, &CMainFrame::OnFileOpen)
	ON_COMMAND(ID_APP_EXIT, &CMainFrame::OnAppExit)
	ON_COMMAND(ID_ABOUT_PROGRAM, &CMainFrame::OnAboutProgram)
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_INFORMATION_NEW, &CMainFrame::OnInformationNew)
	ON_UPDATE_COMMAND_UI(ID_INFORMATION_NEW, &CMainFrame::OnUpdateInformationNew)
	ON_NOTIFY(TBN_DROPDOWN, AFX_IDW_TOOLBAR, OnDropDownFileNewButtonClicked)
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // 상태 줄 표시기
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

// CMainFrame 생성/소멸

CMainFrame::CMainFrame() noexcept :
	m_btmToolbar(*new CBitmap),
	m_btmToolbarDisable(*new CBitmap),
	m_btmToolbarClient(*new CBitmap),
	m_imglToolbar(*new CImageList),
	m_imglToolbarDisbale(*new CImageList),
	m_imglToolbarClient(*new CImageList),
	m_strExtension(*new CString(L".flp")),
	m_strProgramName(*new CString),
	m_strDefaultName(*new CString),
	m_strInfoViewName(*new CString),
	m_i32NameIndex(0),
	m_i32WindowCnt(0),
	m_i32WindowIndex(0),
	m_bChildFrmClosed(true),
	m_bMaximized(false),
	m_bPrevMaximized(false),
	m_bInfoViewActivated(false),
	m_mapViewData(*new std::map<int32_t, CViewData*>),
	m_pFormView(nullptr),
	m_pFormDoc(nullptr)
{
	m_strDefaultName.LoadStringW(IDS_DEFAULT_TITLE);
	m_strInfoViewName.LoadStringW(IDS_INFORMATION_TITLE);
}

CMainFrame::~CMainFrame()
{
	m_btmToolbar.DeleteObject();
	m_btmToolbarDisable.DeleteObject();
	m_btmToolbarClient.DeleteObject();
	delete& m_btmToolbar;
	delete& m_btmToolbarDisable;
	delete& m_btmToolbarClient;
	delete& m_imglToolbar;
	delete& m_imglToolbarDisbale;
	delete& m_imglToolbarClient;
	delete& m_strExtension;
	delete& m_strProgramName;
	delete& m_strDefaultName;
	delete& m_strInfoViewName;
	delete& m_mapViewData;
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	if (!m_wndToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME_WINDOW))
	{
		TRACE0("도구 모음을 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}

	if(!m_wndToolBarClient.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
	   !m_wndToolBarClient.LoadToolBar(IDR_MAINFRAME_CLIENT))
	{
		TRACE0("도구 모음을 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}

	if (!m_wndStatusBar.Create(this))
	{
		TRACE0("상태 표시줄을 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}

	m_wndToolBar.ShowWindow(SW_HIDE);
	m_wndStatusBar.SetIndicators(indicators, sizeof(indicators)/sizeof(UINT));

	CRect rtCombo;

	m_wndToolBar.GetItemRect(0, &rtCombo);

	rtCombo.left += 120;
	rtCombo.right = rtCombo.left + 105;
	rtCombo.bottom = rtCombo.top + 250;

	if(!m_cbbLineThickness.Create(CBS_DROPDOWN | WS_VISIBLE | WS_VSCROLL, rtCombo, &m_wndToolBar, IDC_LINE_THICKNESS))
	{
		TRACE0("콤보 박스를 만들지 못했습니다.\n");
		return FALSE;
	}

	m_cbbLineThickness.AddString(_T("1 px"));
	m_cbbLineThickness.AddString(_T("3 px"));
	m_cbbLineThickness.AddString(_T("5 px"));
	m_cbbLineThickness.SetCurSel(0);
	m_cbbLineThickness.ShowWindow(SW_SHOW);
	m_cbbLineThickness.UpdateWindow();

	rtCombo.left = rtCombo.right + 5;
	rtCombo.right = rtCombo.left + 120;

	if(!m_cbbLineColor.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_AUTOHSCROLL, rtCombo, &m_wndToolBar, IDC_LINE_COLOR))
	{
		TRACE0("콤보 박스를 만들지 못했습니다.\n");
		return FALSE;
	}

	m_cbbLineColor.AddString(_T("BLACK"));
	m_cbbLineColor.AddString(_T("LIGHTRED"));
	m_cbbLineColor.AddString(_T("LIME"));
	m_cbbLineColor.AddString(_T("BLUE"));
	m_cbbLineColor.AddString(_T("User defined"));
	m_cbbLineColor.SetCurSel(0);
	m_cbbLineColor.ShowWindow(SW_SHOW);
	m_cbbLineColor.UpdateWindow();
	m_btmToolbar.LoadBitmapW(IDB_TOOLBAR);
	m_btmToolbarDisable.LoadBitmapW(IDB_TOOLBAR_DISABLE);
	m_btmToolbarClient.LoadBitmapW(IDB_TOOLBAR_CLIENT);

	if(!m_imglToolbar.Create(16, 15, ILC_COLOR8 | ILC_MASK, 0, 1))
	{
		TRACE0("이미지리스트를 만들지 못했습니다.\n");
		return FALSE;
	}

	if(!m_imglToolbarDisbale.Create(16, 15, ILC_COLOR8 | ILC_MASK, 0, 1))
	{
		TRACE0("이미지리스트를 만들지 못했습니다.\n");
		return FALSE;
	}

	if(!m_imglToolbarClient.Create(16, 15, ILC_COLOR8 | ILC_MASK, 0, 1))
	{
		TRACE0("이미지리스트를 만들지 못했습니다.\n");
		return FALSE;
	}

	m_imglToolbar.Add(&m_btmToolbar, RGB(255, 0, 255));
	m_imglToolbarDisbale.Add(&m_btmToolbarDisable, RGB(255, 0, 255));
	m_imglToolbarClient.Add(&m_btmToolbarClient, RGB(255, 0, 255));
	m_wndToolBar.GetToolBarCtrl().SetImageList(&m_imglToolbar);
	m_wndToolBar.GetToolBarCtrl().SetDisabledImageList(&m_imglToolbarDisbale);
	m_wndToolBarClient.GetToolBarCtrl().SetImageList(&m_imglToolbarClient);

	DWORD dwExStyle;
	DWORD dwStyle;

	dwExStyle = TBSTYLE_EX_DRAWDDARROWS; //client toolbar dropdown button
	m_wndToolBarClient.GetToolBarCtrl().SendMessage(TB_SETEXTENDEDSTYLE, 0, (LPARAM)dwExStyle);

	dwStyle = m_wndToolBarClient.GetButtonStyle(m_wndToolBarClient.CommandToIndex(ID_FILE_NEW));
	dwStyle |= TBSTYLE_DROPDOWN;

	m_wndToolBarClient.SetButtonStyle(m_wndToolBarClient.CommandToIndex(ID_FILE_NEW), dwStyle);

	m_wndToolBar.GetToolBarCtrl().SendMessage(TB_SETEXTENDEDSTYLE, 0, (LPARAM)dwExStyle); //window toolbar dropdown button

	dwStyle = m_wndToolBar.GetButtonStyle(m_wndToolBar.CommandToIndex(ID_FILE_NEW));
	dwStyle |= TBSTYLE_DROPDOWN;

	m_wndToolBar.SetButtonStyle(m_wndToolBar.CommandToIndex(ID_FILE_NEW), dwStyle);
	
	CLSYMDIPainterApp* pAppTemp = (CLSYMDIPainterApp*)AfxGetApp();
	CString strNameIndex, strName;

	if(!pAppTemp)
		return FALSE;

	m_strProgramName = pAppTemp->m_pszAppName;

	m_strProgramName.Append(L" - ");

	return 0;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	if( !CMDIFrameWnd::PreCreateWindow(cs) )
		return FALSE;

	cs.style &= ~(int32_t)FWS_ADDTOTITLE;	

	return TRUE;
}

// CMainFrame 진단

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CMDIFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CMDIFrameWnd::Dump(dc);
}
#endif //_DEBUG


// CMainFrame 메시지 처리기

LRESULT CMainFrame::OnUpdateToolBar(WPARAM wParam, LPARAM lParam)
{
	BOOL bReturn = FALSE;

	do
	{
		m_wndToolBar.GetToolBarCtrl().EnableButton(ID_FILE_SAVE, (BOOL)wParam);
		m_wndToolBar.GetToolBarCtrl().EnableButton(ID_FILE_CLOSE, TRUE);

		bReturn = TRUE;
	}
	while(false);

	return bReturn;
}

LRESULT CMainFrame::OnUpdateComboboxThickness(WPARAM wParam, LPARAM lParam)
{
	BOOL bReturn = FALSE;
	int32_t i32Index;

	do
	{
		i32Index = (int32_t)wParam - 49;

		m_cbbLineThickness.SetCurSel(i32Index);
		m_cbbLineThickness.Invalidate();
		m_cbbLineThickness.UpdateWindow();

		bReturn = TRUE;
	}
	while(false);


	return bReturn;
}

LRESULT CMainFrame::OnUpdateComboboxColor(WPARAM wParam, LPARAM lParam)
{
	BOOL bReturn = FALSE;
	int32_t i32Index;

	do
	{
		i32Index = (int32_t)wParam - 49;

		m_cbbLineColor.SetCurSel(i32Index);
		m_cbbLineColor.Invalidate();
		m_cbbLineColor.UpdateWindow();

		bReturn = TRUE;
	}
	while(false);


	return LRESULT();
}


CComboBox& CMainFrame::GetComboBoxLineColor()
{
	return m_cbbLineColor;
}


CComboBox& CMainFrame::GetComboBoxLineThickness()
{
	return m_cbbLineThickness;
}


CToolBar& CMainFrame::GetToolbar()
{
	return m_wndToolBar;
}

LSYMDIPainterFormView* CMainFrame::GetFormView()
{
	return m_pFormView;
}


bool CMainFrame::SwitchToolbar()
{
	bool bReturn = false;

	do
	{
		if(m_bInfoViewActivated == true)
		{
			m_wndToolBar.ShowWindow(SW_HIDE);
			m_wndToolBarClient.ShowWindow(SW_SHOW);
		}
		else if(m_i32WindowCnt > 0)
		{
			m_wndToolBarClient.ShowWindow(SW_HIDE);
			m_wndToolBar.ShowWindow(SW_SHOW);
		}
		else
		{
			m_wndToolBar.ShowWindow(SW_HIDE);
			m_wndToolBarClient.ShowWindow(SW_SHOW);
		}

		RecalcLayout();
		RedrawWindow();
		UpdateWindow();

		bReturn = true;
	}
	while(false);

	return false;
}


void CMainFrame::OnClose()
{
	bool bReturn = false;
	bool bCloseSuccess;
	int32_t i32FileNewMsgboxRes;
	CLSYMDIPainterView* pViewTemp = nullptr;
	CMDIChildWnd* pChildWndTemp = nullptr;
	CChildFrame* pChildFrmTemp = nullptr;

	do
	{
		bCloseSuccess = true;
		i32FileNewMsgboxRes = MessageBox(L"Do you really want to quit the program?", L"Exit Program", MB_OKCANCEL);

		if(i32FileNewMsgboxRes == IDOK)
		{
			if(m_pFormDoc != nullptr)
			{
				m_pFormDoc->OnCloseDocument();

				m_pFormDoc = nullptr;
				m_pFormView = nullptr;
			}

			pChildWndTemp = MDIGetActive();

			while(pChildWndTemp != nullptr && pChildWndTemp->IsKindOf(RUNTIME_CLASS(CMDIChildWnd)))
			{
				pChildFrmTemp = (CChildFrame*)pChildWndTemp;
				pViewTemp = (CLSYMDIPainterView*)pChildFrmTemp->GetActiveView();

				if(!pViewTemp)
				{
					bCloseSuccess = false;
					break;
				}

				pViewTemp->OnFileClose();

				if(m_bChildFrmClosed == false)
				{
					m_bChildFrmClosed = true;
					bCloseSuccess = false;
					break;
				}

				pChildWndTemp = MDIGetActive();
			}

			if(bCloseSuccess == false)
				break;
		}
		else if(i32FileNewMsgboxRes == IDCANCEL)
			break;

		bReturn = true;
	}
	while(false);

	if(bReturn == true)
		CFrameWnd::OnClose();
}


void CMainFrame::OnFileNew()
{
	CDocTemplate* pDocTPTemp = nullptr;
	CLSYMDIPainterApp* pAppTemp = nullptr;
	CLSYMDIPainterDoc* pDocTemp = nullptr;
	CLSYMDIPainterView* pViewTemp = nullptr;
	CChildFrame* pChildFrmTemp = nullptr;
	POSITION posTemp;
	
	do
	{
		pAppTemp = (CLSYMDIPainterApp*)AfxGetApp();

		if(!pAppTemp)
			break;

		posTemp = pAppTemp->GetFirstDocTemplatePosition();

		if(posTemp == NULL)
			break;

		pDocTPTemp = pAppTemp->GetNextDocTemplate(posTemp);

		if(!pDocTPTemp)
			break;

		m_i32WindowCnt++;

		if(m_i32WindowCnt == 1)
			SwitchToolbar();
		
		pDocTemp = (CLSYMDIPainterDoc*)pDocTPTemp->OpenDocumentFile(NULL, FALSE);

		if(!pDocTemp)
			break;

		if(pDocTemp->GetView(&pViewTemp) == false)
			break;

		pChildFrmTemp = (CChildFrame*)pViewTemp->GetParent();

		if(!pChildFrmTemp)
			break;
		
		SetFileName(&m_strDefaultName, true, pChildFrmTemp);
		pChildFrmTemp->ShowWindow(SW_SHOW);
		pChildFrmTemp->BringWindowToTop();
		pViewTemp->SetWindowIndex(m_i32WindowIndex);
		pViewTemp->InitData(&CString(), false);

		m_i32WindowIndex++;
	}
	while(false);
}


void CMainFrame::OnFileOpen()
{
	CDocTemplate* pDocTPTemp = nullptr;
	CWinApp* pAppTemp = nullptr;
	CLSYMDIPainterDoc* pDocTemp = nullptr;
	CLSYMDIPainterView* pViewTemp = nullptr;
	CChildFrame* pChildFrmTemp = nullptr;
	POSITION posTemp;
	CString strFilePath, strExtension;
	
	do
	{
		CFileDialog fileDlgOpen(TRUE, _T("flp"), NULL, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, _T("Fourth Logic Paint(*.flp)|*.flp|All Files(*.*)|*.*||"), this);
		
		if(fileDlgOpen.DoModal() == IDOK)
		{
			pAppTemp = AfxGetApp();
			strFilePath = fileDlgOpen.GetPathName();
			strExtension = strFilePath.Right(strFilePath.GetLength() - strFilePath.ReverseFind(L'.'));
			
			if(!pAppTemp)
				break;

			posTemp = pAppTemp->GetFirstDocTemplatePosition();
		
			if(posTemp == NULL)
				break;

			pDocTPTemp = pAppTemp->GetNextDocTemplate(posTemp);
			
			if(!pDocTPTemp)
				break;
		
			pDocTemp = (CLSYMDIPainterDoc*)pDocTPTemp->OpenDocumentFile(NULL, FALSE);
			
			if(!pDocTemp)
				break;

			if(pDocTemp->GetView(&pViewTemp) == false)
				break;
			
			if(strExtension.CompareNoCase(m_strExtension) != 0 || pDocTemp->LoadFile(strFilePath) == false)
			{
				pDocTemp->OnCloseDocument();
				AfxMessageBox(_T("Failed to load file."));
				
				break;
			}

			m_i32WindowCnt++;

			if(m_i32WindowCnt == 1)
				SwitchToolbar();

			pChildFrmTemp = (CChildFrame*)pViewTemp->GetParent();

			if(!pChildFrmTemp)
				break;
			
			SetFileName(&fileDlgOpen.GetFileTitle(), false, pChildFrmTemp);
			pChildFrmTemp->ShowWindow(SW_SHOW);
			pChildFrmTemp->BringWindowToTop();
			pViewTemp->SetWindowIndex(m_i32WindowIndex);
			pViewTemp->InitData(&strFilePath, true);

			m_i32WindowIndex++;
		}
	}
	while(false);
}


bool CMainFrame::SetFileName(CString* pStrFileName, bool bNewFile, CChildFrame* pChildFrm)
{
	bool bReturn = false;
	CString strName, strIndex;
	CLSYMDIPainterView* pViewTemp = nullptr;
	
	do
	{
		if(!pChildFrm)
			break;
		
		pViewTemp = (CLSYMDIPainterView*)pChildFrm->GetActiveView();

		if(!pViewTemp)
			break;

		strName = *pStrFileName;

		if(bNewFile == true)
		{
			m_i32NameIndex++;
			strIndex.Format(L"%hs", std::to_string(m_i32NameIndex).c_str());
			strName.Append(strIndex);
		}		

		SetWindowText(m_strProgramName + strName);

		if(m_bMaximized == true)
			pChildFrm->SetWindowTextW(L"");
		else
			pChildFrm->SetWindowTextW(strName);

		pChildFrm->SetTitle(strName);
		pViewTemp->SetFileName(strName);

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CMainFrame::OnChildFrameClosed(bool bClosed)
{
	bool bReturn = false;

	do
	{
		if(bClosed == true)
		{
			m_i32WindowCnt--;

			if(m_i32WindowCnt == 0)
			{
				m_bMaximized = false;

				SetWindowText(m_strProgramName.Left(m_strProgramName.GetLength() - 3));
				SwitchToolbar();
			}
		}
		else
			m_bChildFrmClosed = false;

		bReturn = true;
	}
	while(false);

	return bReturn;
}


bool CMainFrame::UpdateViewData(int32_t i32ViewIndex, CViewData* pViewDataNew)
{
	bool bReturn = false;
	std::map<int32_t, CViewData*>::iterator iterView;

	do
	{
		iterView = m_mapViewData.find(i32ViewIndex);

		if(iterView != m_mapViewData.end())
		{
			iterView->second->m_strName = pViewDataNew->m_strName;
			iterView->second->m_f64OffsetX = pViewDataNew->m_f64OffsetX;
			iterView->second->m_f64OffsetY = pViewDataNew->m_f64OffsetY;
			iterView->second->m_f64Scale = pViewDataNew->m_f64Scale;
			iterView->second->m_bModified = pViewDataNew->m_bModified;
		}
		else
			m_mapViewData[i32ViewIndex] = pViewDataNew;

		if(m_pFormView)
			m_pFormView->UpdateTable(i32ViewIndex, m_mapViewData[i32ViewIndex]);
	}
	while(false);

	return bReturn;
}

bool CMainFrame::GetViewData(std::map<int32_t, CViewData*>** ppViewData)
{
	bool bReturn = false;

	do
	{
		*ppViewData = &m_mapViewData;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CMainFrame::DeleteViewData(int32_t i32ViewIndex)
{
	bool bReturn = false;

	do
	{
		m_mapViewData.erase(i32ViewIndex);

		if(m_pFormView)
			m_pFormView->DeleteTable(i32ViewIndex);

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CMainFrame::SetMaximized(bool bMaximized, bool bPrevMaximized)
{
	bool bReturn = false;

	do
	{
		m_bMaximized = bMaximized;
		m_bPrevMaximized = bPrevMaximized;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CMainFrame::GetMaximized(bool& bMaximized, bool& bPrevMaximized)
{
	bool bReturn = false;

	do
	{
		bMaximized = m_bMaximized;
		bPrevMaximized = m_bPrevMaximized;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CMainFrame::UpdateChildFrameTitle()
{
	bool bReturn = false;
	bool bUpdateSuccess = true;
	CDocTemplate* pDocTPTemp = nullptr;
	CLSYMDIPainterApp* pAppTemp = nullptr;
	CLSYMDIPainterDoc* pDocTemp = nullptr;
	CLSYMDIPainterView* pViewTemp = nullptr;
	CChildFrame* pChildFrmTemp = nullptr;
	POSITION posDocTP, posDoc, posView;

	do
	{
		pAppTemp = (CLSYMDIPainterApp*)AfxGetApp();

		if(!pAppTemp)
			break;

		posDocTP = pAppTemp->GetFirstDocTemplatePosition();
		pDocTPTemp = pAppTemp->GetNextDocTemplate(posDocTP);

		if(!pDocTPTemp)
			break;

		posDoc = pDocTPTemp->GetFirstDocPosition();

		while(posDoc != NULL)
		{
			pDocTemp = (CLSYMDIPainterDoc*)pDocTPTemp->GetNextDoc(posDoc);

			if(!pDocTemp)
			{
				bUpdateSuccess = false;
				break;
			}

			posView = pDocTemp->GetFirstViewPosition();
			pViewTemp = (CLSYMDIPainterView*)pDocTemp->GetNextView(posView);
			
			if(!pViewTemp)
			{
				bUpdateSuccess = false;
				break;
			}

			pChildFrmTemp = (CChildFrame*)pViewTemp->GetParent();

			if(!pChildFrmTemp)
			{
				bUpdateSuccess = false;
				break;
			}

			pChildFrmTemp->UpdateTitle(m_bMaximized);
		}
		
		if(bUpdateSuccess == false)
			break;

		if(m_pFormView)
		{
			ChildFrmForm* pChildFrmForm = (ChildFrmForm * )m_pFormView->GetParent();

			if(!pChildFrmForm)
				break;

			pChildFrmForm->UpdateTitle(m_bMaximized);
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CMainFrame::OnChildFrameFormClosed()
{
	bool bReturn = false;

	do
	{
		SetInfoViewActivated(false);

		m_pFormDoc = nullptr;
		m_pFormView = nullptr;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CMainFrame::SetInfoViewActivated(bool bActivated)
{
	bool bReturn = false;

	do
	{
		if(m_bInfoViewActivated != bActivated)
		{
			if(bActivated == true)
				SetWindowText(m_strProgramName + m_strInfoViewName);
			else
			{
				if(m_i32WindowCnt == 0)
				{
					m_bMaximized = false;

					SetWindowText(m_strProgramName.Left(m_strProgramName.GetLength() - 3));
				}
				else
				{
					CChildFrame* pChildFrm = (CChildFrame*)GetActiveFrame();
					CString strTitle;

					if(!pChildFrm)
						break;

					pChildFrm->GetTitle(strTitle);
					SetWindowText(m_strProgramName + strTitle);
				}
			}

			m_bInfoViewActivated = bActivated;
			
			SwitchToolbar();
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}


bool CMainFrame::IsFormViewExist(bool& bExist)
{
	bool bReturn = false;

	do
	{
		if(m_pFormDoc)
			bExist = true;
		else
			bExist = false;

		bReturn = true;
	}
	while(false);

	return bReturn;
}


void CMainFrame::OnAppExit()
{
	do
	{
		OnClose();
	}
	while(false);
}


void CMainFrame::OnAboutProgram()
{
	do
	{
		CDialog dlgAboutProgram(IDD_ABOUTBOX, this);

		dlgAboutProgram.DoModal();
	}
	while(false);
}


void CMainFrame::OnContextMenu(CWnd* pWnd, CPoint point)
{
	CMenu mnPopup;
	CMenu* pMnTemp = nullptr;

	do
	{
		mnPopup.LoadMenuW(IDR_POPUP_CLIENT);

		pMnTemp = mnPopup.GetSubMenu(0);

		if(!pMnTemp)
			break;

		pMnTemp->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this);
	}
	while(false);
}


void CMainFrame::OnInformationNew()
{
	CDocTemplate* pDocTPTemp = nullptr;
	CLSYMDIPainterApp* pAppTemp = nullptr;
	LSYMDIPainterFormDoc* pFormDocTemp = nullptr;
	LSYMDIPainterFormView* pFormViewTemp = nullptr;
	ChildFrmForm* pFormChild = nullptr;
	POSITION posTemp;

	do
	{
		pAppTemp = (CLSYMDIPainterApp*)AfxGetApp();

		if(!pAppTemp)
			break;

		posTemp = pAppTemp->GetFirstDocTemplatePosition();

		pAppTemp->GetNextDocTemplate(posTemp);

		pDocTPTemp = pAppTemp->GetNextDocTemplate(posTemp);

		if(!pDocTPTemp)
			break;

		pFormDocTemp = (LSYMDIPainterFormDoc*)pDocTPTemp->OpenDocumentFile(NULL);
		m_pFormDoc = pFormDocTemp;

		if(!pFormDocTemp)
			break;

		posTemp = pFormDocTemp->GetFirstViewPosition();
		m_pFormView = (LSYMDIPainterFormView*)pFormDocTemp->GetNextView(posTemp);
		pFormChild = (ChildFrmForm*)m_pFormView->GetParent();

		if(!pFormChild)
			break;

		SetWindowText(m_strProgramName + m_strInfoViewName);

		if(m_bMaximized == true)
			pFormChild->SetWindowTextW(L"");
		else
			pFormChild->SetWindowTextW(m_strInfoViewName);

		pFormChild->SetTitle(m_strInfoViewName);
	}
	while(false);
}


void CMainFrame::OnUpdateInformationNew(CCmdUI* pCmdUI)
{
	do
	{
		if(!m_pFormDoc)
			pCmdUI->Enable(TRUE);
		else
			pCmdUI->Enable(FALSE);
	}
	while(false);
}

void CMainFrame::OnDropDownFileNewButtonClicked(NMHDR* pNmHdr, LRESULT* pLRes)
{
	CWnd* pWnd = nullptr;
	NMTOOLBAR* pNmToolbar = nullptr;
	UINT32 u32ID;
	CMenu mnFileNew;
	CMenu* pMnFileNew = nullptr;
	CRect rtFilenew;

	do
	{
		pNmToolbar = (NMTOOLBAR*)pNmHdr;
		
		if(!pNmToolbar)
			break;

		switch(pNmToolbar->iItem)
		{
		case ID_FILE_NEW:
			{
				pWnd = &m_wndToolBarClient;
				u32ID = IDR_TOOLBAR_DROPDOWN;
				break;
			}
		default:
			break;
		}

		mnFileNew.LoadMenu(u32ID);

		pMnFileNew = mnFileNew.GetSubMenu(0);

		if(!pMnFileNew || !pWnd)
			break;

		pWnd->SendMessage(TB_GETRECT, pNmToolbar->iItem, (LPARAM)&rtFilenew);
		pWnd->ClientToScreen(&rtFilenew);
		pMnFileNew->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_VERTICAL, rtFilenew.right - 15, rtFilenew.bottom, this, &rtFilenew);
	}
	while(false);
}
