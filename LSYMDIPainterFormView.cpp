// LSYMDIPainterFormView.cpp: 구현 파일
//

#include "pch.h"
#include "LSYMDIPainter.h"
#include "LSYMDIPainterFormView.h"

// LSYMDIPainterFormView

IMPLEMENT_DYNCREATE(LSYMDIPainterFormView, CFormView)

LSYMDIPainterFormView::LSYMDIPainterFormView()
	: CFormView(IDD_LSYMDIPainterFormView),
	m_mapListControl(*new std::map<int32_t, CListControlViewData*>),
	m_i32WindowWidth{},
	m_i32WindowHeight{},
	m_i32TableWidth(270),
	m_i32TableHeight(104),
	m_i32TableInterval(20),
	m_i32ScrollbarWidth(17),
	m_i32WidthMax(0),
	m_i32HeightMax(0),
	m_i32ListLength(6),
	m_i32UpdateCnt(0),
	m_i32HScrollPos(0),
	m_i32VScrollPos(0),
	m_sLineColorBackgrd(RGB(255, 255, 255)),
	m_pLcUpdated(nullptr),
	m_mapViewData(*new std::map<int32_t, CViewData*>),
	m_bVScrollExist(false),
	m_bHScrollExist(false)
{
	m_i32NextTablePosLeft = m_i32TableInterval;
	m_i32NextTablePosTop = m_i32TableInterval;
}

LSYMDIPainterFormView::~LSYMDIPainterFormView()
{
	std::map<int32_t, CListControlViewData*>::iterator iterListCtrl;

	iterListCtrl = m_mapListControl.begin();

	while(iterListCtrl != m_mapListControl.end())
	{
		delete iterListCtrl->second;

		iterListCtrl = m_mapListControl.erase(iterListCtrl);
	}

	std::map<int32_t, CViewData*>::iterator iterViewData;

	iterViewData = m_mapViewData.begin();

	while(iterViewData != m_mapViewData.end())
	{
		delete iterViewData->second;

		iterViewData = m_mapViewData.erase(iterViewData);
	}

	CMainFrame* pMfTemp = (CMainFrame*)AfxGetMainWnd();

	if(pMfTemp != nullptr)
		pMfTemp->OnChildFrameFormClosed();

	delete& m_mapListControl;
	delete& m_mapViewData;
}


void LSYMDIPainterFormView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(LSYMDIPainterFormView, CFormView)
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_COMMAND(ID_FILE_NEW, &LSYMDIPainterFormView::OnFileNew)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_COMMAND(ID_FILE_OPEN, &LSYMDIPainterFormView::OnFileOpen)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_LISTCTRL, OnCustomDrawListCtrl)
	ON_WM_MOUSEWHEEL()
	ON_WM_LBUTTONDOWN()
	ON_MESSAGE(WM_UPDATE_VIEWDATA, OnUpdateTable)
	ON_WM_CREATE()
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
END_MESSAGE_MAP()


// LSYMDIPainterFormView 진단

#ifdef _DEBUG
void LSYMDIPainterFormView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void LSYMDIPainterFormView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// LSYMDIPainterFormView 메시지 처리기


void LSYMDIPainterFormView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	CMainFrame* pMfTemp = nullptr;
	std::map<int32_t, CViewData*>::iterator iterData;
	std::map<int32_t, CViewData*>* pMapViewData = nullptr;
	CRect rtTemp;
	CSize sizeTotal;
	
	do
	{
		ModifyStyle(NULL, WS_CLIPCHILDREN);
		GetClientRect(rtTemp);

		m_i32WindowWidth = rtTemp.Width();
		m_i32WindowHeight = rtTemp.Height();

		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;
		
		pMfTemp->GetViewData(&pMapViewData);

		if(!pMapViewData)
			break;

		iterData = pMapViewData->begin();

		while(iterData != pMapViewData->end())
		{
			CreateTable(iterData->first, iterData->second);

			iterData++;
		}

		m_i32HeightMax = m_i32NextTablePosTop + m_i32TableHeight;
	}
	while(false);
}


int LSYMDIPainterFormView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if(CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;

	return 0;
}


bool LSYMDIPainterFormView::CreateTable(int32_t i32Index, CViewData* pViewData)
{
	bool bReturn = false;
	CListControlViewData* pLcNew = nullptr;
	CViewData* pViewDataNew = nullptr;
	CRect rtTable;
	const int32_t i32ListLength = 6;
	LPWSTR arrLstrItemName[i32ListLength] = { L"Item", L"Filename", L"Offset X", L"Offset Y", L"Scale", L"Modified" };
	CString strInput;
	
	do
	{
		pLcNew = new CListControlViewData;

		if(!pLcNew)
			break;

		pViewDataNew = new CViewData;

		if(!pViewDataNew)
		{
			delete pLcNew;
			break;
		}
		
		pViewDataNew->m_strName = pViewData->m_strName;
		pViewDataNew->m_f64OffsetX = pViewData->m_f64OffsetX;
		pViewDataNew->m_f64OffsetY = pViewData->m_f64OffsetY;
		pViewDataNew->m_f64Scale = pViewData->m_f64Scale;
		pViewDataNew->m_bModified = pViewData->m_bModified;
		m_mapViewData[i32Index] = pViewDataNew;

		rtTable.SetRect(m_i32NextTablePosLeft, m_i32NextTablePosTop, m_i32NextTablePosLeft + m_i32TableWidth, m_i32NextTablePosTop + m_i32TableHeight);

		pLcNew->Create(WS_CHILD | WS_VISIBLE | LVS_REPORT | WS_BORDER | LVS_NOSORTHEADER | LVS_NOSCROLL, rtTable, this, IDC_LISTCTRL);
		pLcNew->ModifyStyle(0, LVS_NOCOLUMNHEADER);
		pLcNew->InsertColumn(1, L"Item", LVCFMT_CENTER, m_i32TableWidth / 2);
		pLcNew->InsertColumn(2, L"Value", LVCFMT_CENTER, m_i32TableWidth / 2);
		pLcNew->SetExtendedStyle(pLcNew->GetExtendedStyle() | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);

		for(int32_t i32I = 0; i32I < i32ListLength; i32I++)
			pLcNew->InsertItem(i32I, arrLstrItemName[i32I]);
	
		pLcNew->SetItemText(0, 1, L"Value");
		pLcNew->SetItemText(1, 1, pViewData->m_strName);
		strInput.Format(L"%f", pViewData->m_f64OffsetX);
		pLcNew->SetItemText(2, 1, strInput);
		strInput.Format(L"%f", pViewData->m_f64OffsetY);
		pLcNew->SetItemText(3, 1, strInput);
		strInput.Format(L"%f%c", pViewData->m_f64Scale, 'x');
		pLcNew->SetItemText(4, 1, strInput);
		
		if(pViewData->m_bModified == true)
			strInput = L"Yes";
		else
			strInput = L"No";

		pLcNew->SetItemText(5, 1, strInput);

		m_mapListControl[i32Index] = pLcNew;

		RelocateTable(true);

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool LSYMDIPainterFormView::UpdateTable(int32_t i32Index, CViewData* pViewData)
{
	bool bReturn = false;
	std::map<int32_t, CListControlViewData*>::iterator iterListCtrl;
	std::map<int32_t, CViewData*>::iterator iterViewData;
	CString strInput;

	do
	{
		iterListCtrl = m_mapListControl.find(i32Index);

		if(iterListCtrl != m_mapListControl.end())
		{
			m_pLcUpdated = iterListCtrl->second;

			m_pLcUpdated->SetRedraw(FALSE);
			m_pLcUpdated->SetItemText(1, 1, pViewData->m_strName);
			ConvertDoubleToScientific(pViewData->m_f64OffsetX, strInput);
			m_pLcUpdated->SetItemText(2, 1, strInput);
			ConvertDoubleToScientific(pViewData->m_f64OffsetY, strInput);
			m_pLcUpdated->SetItemText(3, 1, strInput);
			ConvertDoubleToScientific(pViewData->m_f64Scale, strInput);
			strInput.AppendChar('x');
			m_pLcUpdated->SetItemText(4, 1, strInput);

			if(pViewData->m_bModified == true)
				strInput = L"Yes";
			else
				strInput = L"No";

			m_pLcUpdated->SetItemText(5, 1, strInput);
			m_pLcUpdated->SetRedraw(TRUE);
		}
		else
			CreateTable(i32Index, pViewData);

		iterViewData = m_mapViewData.find(i32Index);

		if(iterViewData != m_mapViewData.end())
		{
			iterViewData->second->m_strName = pViewData->m_strName;
			iterViewData->second->m_f64OffsetX = pViewData->m_f64OffsetX;
			iterViewData->second->m_f64OffsetY = pViewData->m_f64OffsetY;
			iterViewData->second->m_f64Scale = pViewData->m_f64Scale;
			iterViewData->second->m_bModified = pViewData->m_bModified;
		}
		
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool LSYMDIPainterFormView::DeleteTable(int32_t i32Index)
{
	bool bReturn = false;
	std::map<int32_t, CListControlViewData*>::iterator iterListCtrl;
	std::map<int32_t, CViewData*>::iterator iterViewData;
	
	do
	{
		iterListCtrl = m_mapListControl.find(i32Index);

		if(iterListCtrl != m_mapListControl.end())
		{
			delete iterListCtrl->second;
			m_mapListControl.erase(i32Index);
			RelocateTable(true);
		}

		iterViewData = m_mapViewData.find(i32Index);

		if(iterViewData != m_mapViewData.end())
		{
			delete iterViewData->second;
			m_mapViewData.erase(i32Index);
		}

		if(m_mapListControl.empty())
		{
			m_i32VScrollPos = 0;
			m_i32HScrollPos = 0;
		}

		bReturn = true;
	}
	while(false);

	return false;
}

bool LSYMDIPainterFormView::RedrawScrollbar(bool bResize)
{
	bool bReturn = false;
	
	do
	{
		SetScrollbars(bResize);

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool LSYMDIPainterFormView::IsDataEmpty(bool& bEmpty)
{
	bool bReturn = false;

	do
	{
		if(m_mapViewData.empty())
			bEmpty = true;
		else
			bEmpty = false;

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool LSYMDIPainterFormView::GetHeightMax(int32_t& i32HeightMax)
{
	bool bReturn = false;

	do
	{
		i32HeightMax = m_i32HeightMax;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool LSYMDIPainterFormView::RelocateTable(bool bCreatedOrDeleted)
{
	bool bReturn = false;
	bool bLineChange = false;
	std::map<int32_t, CListControlViewData*>::iterator iterData;
	CRect rtTable, rtTemp;
	int32_t i32VertScrollPos, i32HorzScrollPos;
	
	do
	{
		GetClientRect(rtTemp);

		iterData = m_mapListControl.begin();
		m_i32NextTablePosLeft = m_i32TableInterval;
		m_i32NextTablePosTop = m_i32TableInterval;
		i32VertScrollPos = GetScrollPos(SB_VERT);
		i32HorzScrollPos = GetScrollPos(SB_HORZ);
		m_i32VScrollPos = i32VertScrollPos;
		m_i32HScrollPos = i32HorzScrollPos;

		if(rtTemp.Width() > m_mapListControl.size() * (m_i32TableWidth + m_i32TableInterval * 2) && m_i32HeightMax == m_i32TableHeight + m_i32TableInterval && bCreatedOrDeleted == false)
			break;

		while(iterData != m_mapListControl.end())
		{
			if(m_i32NextTablePosLeft + m_i32TableWidth + m_i32TableInterval >= m_i32WindowWidth && m_i32NextTablePosLeft != m_i32TableInterval)
			{
				bLineChange = true;
				m_i32WidthMax = m_i32NextTablePosLeft - m_i32TableInterval * 2;
				m_i32NextTablePosLeft = m_i32TableInterval;
				m_i32NextTablePosTop += m_i32TableHeight + m_i32TableInterval * 2;
			}

			rtTable.SetRect(m_i32NextTablePosLeft - i32HorzScrollPos, m_i32NextTablePosTop - i32VertScrollPos, m_i32NextTablePosLeft - i32HorzScrollPos + m_i32TableWidth, m_i32NextTablePosTop - i32VertScrollPos + m_i32TableHeight);

			m_i32NextTablePosLeft += m_i32TableWidth + m_i32TableInterval * 2;

			iterData->second->SetWindowPos(NULL, rtTable.left, rtTable.top, rtTable.Width(), rtTable.Height(), SWP_NOZORDER | SWP_DRAWFRAME);
			iterData++;
		}

		if(bLineChange == false)
			m_i32WidthMax = m_i32NextTablePosLeft - m_i32TableInterval * 2;

		m_i32HeightMax = m_i32NextTablePosTop + m_i32TableHeight;

		SetScrollbars(false);

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool LSYMDIPainterFormView::ConvertIntegerToScientific(int32_t i32Src, CString& strDst)
{
	bool bReturn = false;
	double f64Temp;

	do
	{
		if(i32Src >= 10000000 || i32Src <= -10000000)
		{
			f64Temp = (double)i32Src;

			strDst.Format(L"%e", f64Temp);
		}
		else
			strDst.Format(L"%d", i32Src);

		bReturn = true;
	}
	while(false);

	return false;
}

bool LSYMDIPainterFormView::ConvertDoubleToScientific(double f64Src, CString& strDst)
{
	bool bReturn = false;
	int32_t i32Digit = 0;

	do
	{
		strDst.Format(_T("%.lf"), f64Src);

		for(int32_t i32Iter = 0; i32Iter < strDst.GetLength(); i32Iter++)
		{
			if(strDst[i32Iter] >= '0' && strDst[i32Iter] <= '9')
				i32Digit++;
		}
		
		if(i32Digit > 7)
			strDst.Format(_T("%.6e"), f64Src);
		else
			strDst.Format(_T("%.6lf"), f64Src);

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool LSYMDIPainterFormView::ReDraw(CPaintDC* pDc)
{
	bool bReturn = false;
	std::map<int32_t, CListControlViewData*>::iterator iterListCtrl;
	CRect rtClip;
	
	do
	{
		iterListCtrl = m_mapListControl.begin();

		while(iterListCtrl != m_mapListControl.end())
		{
			iterListCtrl->second->GetWindowRect(&rtClip);
			ScreenToClient(&rtClip);
			pDc->ExcludeClipRect(&rtClip);
			iterListCtrl++;
		}

		pDc->GetClipBox(&rtClip);
		pDc->FillSolidRect(rtClip, m_sLineColorBackgrd);
		
		bReturn = true;
	}
	while(false);
	
	return bReturn;
}

bool LSYMDIPainterFormView::SetScrollbars(bool bResize)
{
	bool bReturn = false;
	CSize sizeTotal;
	BOOL bHorizontalScrollExist, bVerticalScrollExist;
	
	do
	{
		if(m_mapListControl.size() == 0)
		{
			SetScrollPos(SB_VERT, 0);
			SetScrollPos(SB_HORZ, 0);
			sizeTotal.cx = 0;
			sizeTotal.cy = 0;
			SetScrollSizes(MM_TEXT, sizeTotal);
		}
		else if(bResize == true)
		{
			CheckScrollBars(bHorizontalScrollExist, bVerticalScrollExist);

			if(m_i32WindowWidth <= m_i32TableWidth + m_i32TableInterval * 2)
				m_bHScrollExist = true;
			else
				m_bHScrollExist = false;

			if(m_i32WindowHeight <= m_i32HeightMax + m_i32TableInterval)
				m_bVScrollExist = true;
			else
				m_bVScrollExist = false;

			if(m_bHScrollExist == true && m_bVScrollExist == true)
			{
				sizeTotal.cx = m_i32TableWidth + m_i32TableInterval * 2;
				sizeTotal.cy = m_i32HeightMax + m_i32TableInterval;

				if(bHorizontalScrollExist == FALSE)
					ShowScrollBar(SB_HORZ, TRUE);
				
				if(bVerticalScrollExist == FALSE)
					ShowScrollBar(SB_VERT, TRUE);
			}
			else if(m_bHScrollExist == true)
			{
				sizeTotal.cx = m_i32TableWidth + m_i32TableInterval * 2;
				sizeTotal.cy = 0;

				if(bHorizontalScrollExist == FALSE)
					ShowScrollBar(SB_HORZ, TRUE);
			}
			else if(m_bVScrollExist == true)
			{
				sizeTotal.cx = 0;
				sizeTotal.cy = m_i32HeightMax + m_i32TableInterval;

				if(bVerticalScrollExist == FALSE)
					ShowScrollBar(SB_VERT, TRUE);
			}
			else
			{
				sizeTotal.cx = m_i32TableWidth + m_i32TableInterval * 2;
				sizeTotal.cy = m_i32HeightMax + m_i32TableInterval;
			}

			SetScrollSizes(MM_TEXT, sizeTotal);
			SetScrollPos(SB_HORZ, GetScrollPos(SB_HORZ));
			SetScrollPos(SB_VERT, GetScrollPos(SB_VERT));
		}
		else
		{
			sizeTotal.cx = m_i32TableWidth + m_i32TableInterval * 2;
			sizeTotal.cy = m_i32HeightMax + m_i32TableInterval;

			SetScrollSizes(MM_TEXT, sizeTotal);
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool LSYMDIPainterFormView::MoveTable(int32_t i32Horz, int32_t i32Vert)
{
	bool bReturn = false;
	bool bLineChange = false;
	std::map<int32_t, CListControlViewData*>::iterator iterData;
	CRect rtTable;
	CSize sizeTotal;
	int32_t i32NextTablePosLeft, i32NextTablePosTop;

	do
	{
		iterData = m_mapListControl.begin();
		i32NextTablePosLeft = m_i32TableInterval;
		i32NextTablePosTop = m_i32TableInterval;

		while(iterData != m_mapListControl.end())
		{
			if(i32NextTablePosLeft + m_i32TableWidth + m_i32TableInterval >= m_i32WindowWidth && i32NextTablePosLeft != m_i32TableInterval)
			{
				bLineChange = true;
				m_i32WidthMax = i32NextTablePosLeft - m_i32TableInterval * 2;
				i32NextTablePosLeft = m_i32TableInterval;
				i32NextTablePosTop += m_i32TableHeight + m_i32TableInterval * 2;
			}

			rtTable.SetRect(i32NextTablePosLeft - i32Horz, i32NextTablePosTop - i32Vert, i32NextTablePosLeft - i32Horz + m_i32TableWidth, i32NextTablePosTop - i32Vert + m_i32TableHeight);

			i32NextTablePosLeft += m_i32TableWidth + m_i32TableInterval * 2;

			iterData->second->MoveWindow(rtTable);
			iterData->second->Invalidate();
			iterData++;
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}


HBRUSH LSYMDIPainterFormView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbrTemp;

	do
	{
		hbrTemp = CreateSolidBrush(m_sLineColorBackgrd);
	}
	while(false);

	return hbrTemp;
}


void LSYMDIPainterFormView::OnSize(UINT nType, int cx, int cy)
{	
	CFormView::OnSize(nType, cx, cy);

	do
	{
		m_i32WindowWidth = cx;
		m_i32WindowHeight = cy;

		if(cx <= m_i32WidthMax + m_i32TableInterval && m_i32WidthMax > m_i32TableInterval + m_i32TableWidth)
		{
			m_i32WidthMax -= m_i32TableWidth + m_i32TableInterval * 2;

			RelocateTable(false);
		}
		else if(cx > m_i32WidthMax + m_i32TableWidth + m_i32TableInterval * 3)
		{
			m_i32WidthMax += m_i32TableWidth + m_i32TableInterval * 2;

			RelocateTable(false);
		}

		SetScrollbars(true);
	}
	while(false);
}


void LSYMDIPainterFormView::OnFileNew()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		pMfTemp->OnFileNew();
	}
	while(false);
}

void LSYMDIPainterFormView::OnFileOpen()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		pMfTemp->OnFileOpen();
	}
	while(false);
}


void LSYMDIPainterFormView::OnPaint()
{
	CPaintDC dc(this);
	
	do
	{
		ReDraw(&dc);
	}
	while(false);
}


BOOL LSYMDIPainterFormView::OnEraseBkgnd(CDC* pDC)
{
	return FALSE;
}


void LSYMDIPainterFormView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		pMfTemp->SetInfoViewActivated(true);
	}
	while(false);

	CFormView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}


void LSYMDIPainterFormView::OnCustomDrawListCtrl(NMHDR* pNMHDR, LRESULT* pResult)
{
	NMLVCUSTOMDRAW* pLVCD = nullptr;

	do
	{
		pLVCD = reinterpret_cast<NMLVCUSTOMDRAW*>(pNMHDR);

		if(!pLVCD)
			break;

		*pResult = CDRF_DODEFAULT;

		if(CDDS_PREPAINT == pLVCD->nmcd.dwDrawStage)
			*pResult = CDRF_NOTIFYITEMDRAW;
		else if(CDDS_ITEMPREPAINT == pLVCD->nmcd.dwDrawStage)
		{
			COLORREF crBkgnd = RGB(200, 200, 200);

			if(pLVCD->nmcd.dwItemSpec == 0)
				pLVCD->clrTextBk = crBkgnd;
				
			*pResult = CDRF_DODEFAULT;
		}
	}
	while(false);
}


BOOL LSYMDIPainterFormView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	return CFormView::OnMouseWheel(nFlags, zDelta, pt);
}


void LSYMDIPainterFormView::OnLButtonDown(UINT nFlags, CPoint point)
{
	ChildFrmForm* pChildForm = nullptr;

	do
	{
		pChildForm = (ChildFrmForm*)GetParent();

		if(!pChildForm)
			break;

		SetScrollbars(false);
		this->RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
		pChildForm->RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	}
	while(false);

	CFormView::OnLButtonDown(nFlags, point);
}

LRESULT LSYMDIPainterFormView::OnUpdateTable(WPARAM wParam, LPARAM lParam)
{
	BOOL bReturn = FALSE;
	std::map<int32_t, CListControlViewData*>::iterator iterListCtrl;
	std::map<int32_t, CViewData*>::iterator iterViewData;
	CString strInput;
	CViewData* pViewData = nullptr;
	int32_t i32Index;
	CViewData* pViewDataTemp;
	
	do
	{
		i32Index = (int32_t)wParam;
		pViewData = (CViewData*)lParam;

		if(!pViewData)
			break;

		iterViewData = m_mapViewData.find(i32Index);

		if(iterViewData != m_mapViewData.end())
		{
			iterViewData->second->m_strName = pViewData->m_strName;
			iterViewData->second->m_f64OffsetX = pViewData->m_f64OffsetX;
			iterViewData->second->m_f64OffsetY = pViewData->m_f64OffsetY;
			iterViewData->second->m_f64Scale = pViewData->m_f64Scale;
			iterViewData->second->m_bModified = pViewData->m_bModified;

			m_i32UpdateCnt++;

			if(m_i32UpdateCnt > 20)
			{
				m_i32UpdateCnt = 0;
				m_i32ViewIndex = i32Index;
				iterListCtrl = m_mapListControl.find(i32Index);

				if(iterListCtrl != m_mapListControl.end())
				{
					m_pLcUpdated = iterListCtrl->second;
					pViewDataTemp = iterViewData->second;

					if(!m_pLcUpdated)
						break;

					m_pLcUpdated->SetRedraw(FALSE);
					m_pLcUpdated->SetItemText(1, 1, pViewDataTemp->m_strName);
					ConvertDoubleToScientific(pViewDataTemp->m_f64OffsetX, strInput);
					m_pLcUpdated->SetItemText(2, 1, strInput);
					ConvertDoubleToScientific(pViewDataTemp->m_f64OffsetY, strInput);
					m_pLcUpdated->SetItemText(3, 1, strInput);
					ConvertDoubleToScientific(pViewDataTemp->m_f64Scale, strInput);
					strInput.AppendChar('x');
					m_pLcUpdated->SetItemText(4, 1, strInput);

					if(pViewDataTemp->m_bModified == true)
						strInput = L"Yes";
					else
						strInput = L"No";

					m_pLcUpdated->SetItemText(5, 1, strInput);
					m_pLcUpdated->SetRedraw(TRUE);
					m_pLcUpdated->Invalidate();
					m_pLcUpdated->UpdateWindow();
				}
			}
		}
		
		bReturn = TRUE;
	}
	while(false);

	return LRESULT();
}


void LSYMDIPainterFormView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	do
	{
		if(nSBCode == SB_THUMBTRACK)
			m_i32HScrollPos = nPos;
	}
	while(false);

	CFormView::OnHScroll(nSBCode, nPos, pScrollBar);
}


void LSYMDIPainterFormView::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	do
	{
		if(nSBCode == SB_THUMBTRACK)
			m_i32VScrollPos = nPos;
	}
	while(false);

	CFormView::OnVScroll(nSBCode, nPos, pScrollBar);
}

