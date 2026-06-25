
// LSYMDIPainterView.cpp: CLSYMDIPainterView 클래스의 구현
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS는 미리 보기, 축소판 그림 및 검색 필터 처리기를 구현하는 ATL 프로젝트에서 정의할 수 있으며
// 해당 프로젝트와 문서 코드를 공유하도록 해 줍니다.
#ifndef SHARED_HANDLERS
#include "LSYMDIPainter.h"
#endif

#include "LSYMDIPainterDoc.h"
#include "LSYMDIPainterView.h"
#include "MainFrm.h"
#include "ChildFrm.h"
#include "LSYMDIPainterFormView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CLSYMDIPainterView

IMPLEMENT_DYNCREATE(CLSYMDIPainterView, CView)

BEGIN_MESSAGE_MAP(CLSYMDIPainterView, CView)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_SIZE()
	ON_WM_MOUSEWHEEL()
	ON_WM_MBUTTONDOWN()
	ON_WM_MBUTTONUP()
	ON_WM_ERASEBKGND()
	ON_WM_CREATE()
	ON_UPDATE_COMMAND_UI(ID_ABOUT_PROGRAM, &CLSYMDIPainterView::OnUpdateAboutProgram)
	ON_COMMAND(ID_FILE_SAVE, &CLSYMDIPainterView::OnFileSave)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, &CLSYMDIPainterView::OnUpdateFileSave)
	ON_COMMAND(ID_FILE_NEW, &CLSYMDIPainterView::OnFileNew)
	ON_COMMAND(ID_LINE_THICKNESS1, &CLSYMDIPainterView::OnLineThickness1)
	ON_COMMAND(ID_LINE_THICKNESS2, &CLSYMDIPainterView::OnLineThickness2)
	ON_COMMAND(ID_LINE_THICKNESS3, &CLSYMDIPainterView::OnLineThickness3)
	ON_COMMAND(ID_COLOR_BLACK, &CLSYMDIPainterView::OnColorBlack)
	ON_COMMAND(ID_COLOR_BLUE, &CLSYMDIPainterView::OnColorBlue)
	ON_COMMAND(ID_COLOR_LIGHTRED, &CLSYMDIPainterView::OnColorLightred)
	ON_COMMAND(ID_COLOR_LIME, &CLSYMDIPainterView::OnColorLime)
	ON_UPDATE_COMMAND_UI(ID_LINE_THICKNESS1, &CLSYMDIPainterView::OnUpdateLineThickness1)
	ON_UPDATE_COMMAND_UI(ID_LINE_THICKNESS2, &CLSYMDIPainterView::OnUpdateLineThickness2)
	ON_UPDATE_COMMAND_UI(ID_LINE_THICKNESS3, &CLSYMDIPainterView::OnUpdateLineThickness3)
	ON_UPDATE_COMMAND_UI(ID_COLOR_BLACK, &CLSYMDIPainterView::OnUpdateColorBlack)
	ON_UPDATE_COMMAND_UI(ID_COLOR_BLUE, &CLSYMDIPainterView::OnUpdateColorBlue)
	ON_UPDATE_COMMAND_UI(ID_COLOR_LIGHTRED, &CLSYMDIPainterView::OnUpdateColorLightred)
	ON_UPDATE_COMMAND_UI(ID_COLOR_LIME, &CLSYMDIPainterView::OnUpdateColorLime)
	ON_COMMAND(ID_COLOR_USER_DEFINED, &CLSYMDIPainterView::OnColorUserDefined)
	ON_UPDATE_COMMAND_UI(ID_COLOR_USER_DEFINED, &CLSYMDIPainterView::OnUpdateColorUserDefined)
	ON_WM_CONTEXTMENU()
	ON_UPDATE_COMMAND_UI(ID_FILE_CLOSE, &CLSYMDIPainterView::OnUpdateFileClose)
	ON_CBN_SELCHANGE(IDC_LINE_THICKNESS, &CLSYMDIPainterView::OnCbnSelchangeLineThickness)
	ON_CBN_SELCHANGE(IDC_LINE_COLOR, &CLSYMDIPainterView::OnCbnSelchangeLineColor)
	ON_COMMAND(ID_FILE_CLOSE, &CLSYMDIPainterView::OnFileClose)
	ON_COMMAND(ID_FILE_SAVE_AS, &CLSYMDIPainterView::OnFileSaveAs)
	ON_WM_SYSKEYDOWN()
	ON_COMMAND(ID_FILE_OPEN, &CLSYMDIPainterView::OnFileOpen)
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDBLCLK()
	ON_COMMAND(ID_INFORMATION_NEW, &CLSYMDIPainterView::OnInformationNew)
END_MESSAGE_MAP()

// CLSYMDIPainterView 생성/소멸

CLSYMDIPainterView::CLSYMDIPainterView() noexcept :
	m_bDrawing(false),
	m_bModificated(false),
	m_bCursorInScreen(false),
	m_bWheelClicked(false),
	m_bWheeled(false),
	m_bMaxZoom(false),
	m_bMinZoom(false),
	m_bResize(false),
	m_bClearScreen(false),
	m_bMenuClicked(false),
	m_bFileSaved(false),
	m_bInitialized(false),
	m_f64ZoomScale(1.0),
	m_i32DrawingIndex(0),
	m_i32LineThicknessIndex(ELineThickness_PX1),
	m_i32LineColorIndex(ELineColor_BLACK),
	m_i32ColorArrLength(5),
	m_i32LineThickness(1),
	m_i32ThicknessArrLength(4),
	m_i32WindowCnt(0),
	m_i32ViewDataUpdateCnt(0),
	m_i32WindowIndex(0),
	m_ptdStart(*new CPointF64),
	m_ptdEnd(*new CPointF64),
	m_ptdPivot(*new CPointF64),   //real
	m_ptdOffset(*new CPointF64),  //canvas
	m_ptdPrevScreenCenter(*new CPointF64),
	m_ptdScreenCenter(*new CPointF64),
	m_ptdViewDataOffset(*new CPointF64),
	m_strDefaultName(*new CString),
	m_strName(*new CString),
	m_strUnsavedName(*new CString),
	m_strProgramName(*new CString),
	m_strFilePath(*new CString),
	m_strExtension(*new CString(L".flp")),
	m_btmMemMap(*new CBitmap),
	m_vct2F64Point(*new std::vector<std::vector<CPointF64>>),
	m_vctF64Temp(*new std::vector<CPointF64>),
	m_vctF64ZoomPoint(*new std::vector<CPointF64>),
	m_vctF64ZoomScale(*new std::vector<double>),
	m_sLineColorPen(*new COLORREF(RGB(0, 0, 0))),
	m_penCurrent(*new CPen),
	m_pI32ThicknessID(nullptr),
	m_pI32ColorID(nullptr),
	m_pI32ThicknessValue(nullptr),
	m_pSLineColorValue(false),
	m_viewData(*new CViewData)
{
	m_hAccelTable = LoadAccelerators(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME));
	m_pI32ThicknessID = (int32_t*)malloc(sizeof(int32_t) * m_i32ThicknessArrLength);
	m_pI32ColorID = (int32_t*)malloc(sizeof(int32_t) * m_i32ColorArrLength);
	m_pI32ThicknessValue = (int32_t*)malloc(sizeof(int32_t) * m_i32ThicknessArrLength);
	m_pSLineColorValue = new COLORREF[m_i32ColorArrLength];
	m_strName.LoadString(IDS_DEFAULT_TITLE);

	if(m_pI32ThicknessID)
	{
		m_pI32ThicknessID[0] = ID_LINE_THICKNESS1;
		m_pI32ThicknessID[1] = ID_LINE_THICKNESS2;
		m_pI32ThicknessID[2] = ID_LINE_THICKNESS3;
	}

	if(m_pI32ColorID)
	{
		m_pI32ColorID[0] = ID_COLOR_BLACK;
		m_pI32ColorID[1] = ID_COLOR_LIGHTRED;
		m_pI32ColorID[2] = ID_COLOR_LIME;
		m_pI32ColorID[3] = ID_COLOR_BLUE;
		m_pI32ColorID[4] = ID_COLOR_USER_DEFINED;
	}

	if(m_pI32ThicknessValue)
	{
		m_pI32ThicknessValue[0] = 1;
		m_pI32ThicknessValue[1] = 3;
		m_pI32ThicknessValue[2] = 5;
	}

	if(m_pSLineColorValue)
	{
		m_pSLineColorValue[0] = RGB(0, 0, 0);
		m_pSLineColorValue[1] = RGB(255, 0, 0);
		m_pSLineColorValue[2] = RGB(0, 255, 0);
		m_pSLineColorValue[3] = RGB(0, 0, 255);
	}
}

CLSYMDIPainterView::~CLSYMDIPainterView()
{
	delete& m_ptdStart;
	delete& m_ptdEnd;
	delete& m_ptdPivot;
	delete& m_ptdOffset;
	delete& m_ptdPrevScreenCenter;
	delete& m_ptdScreenCenter;
	delete& m_ptdViewDataOffset;
	delete& m_strDefaultName;
	delete& m_strName;
	delete& m_strUnsavedName;
	delete& m_strProgramName;
	delete& m_strFilePath;
	delete& m_strExtension;
	delete& m_btmMemMap;
	delete& m_vctF64Temp;
	delete& m_vct2F64Point;
	delete& m_vctF64ZoomScale;
	delete& m_vctF64ZoomPoint;
	delete& m_sLineColorPen;
	delete& m_penCurrent;
	delete m_pSLineColorValue;
	delete& m_viewData;
	free(m_pI32ThicknessValue);
	free(m_pI32ThicknessID);
	free(m_pI32ColorID);
}

BOOL CLSYMDIPainterView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	return CView::PreCreateWindow(cs);
}

// CLSYMDIPainterView 그리기

void CLSYMDIPainterView::OnDraw(CDC* pDC)
{
	CLSYMDIPainterDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	do
	{
		if(!pDoc)
			break;

		if(!pDC)
			break;

		ReDrawLines(pDC);
		
		if(m_bDrawing)
			m_ptdStart = m_ptdEnd;

		if(m_bClearScreen == true)
		{
			CRect rtScreen;

			m_bModificated = false;
			m_bClearScreen = false;

			GetClientRect(&rtScreen);
			pDC->FillSolidRect(rtScreen, GetSysColor(COLOR_WINDOW));
			m_vct2F64Point.clear();
			UpdateFileName();
		}
	}
	while(false);
}


// CLSYMDIPainterView 진단

#ifdef _DEBUG
void CLSYMDIPainterView::AssertValid() const
{
	CView::AssertValid();
}

void CLSYMDIPainterView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CLSYMDIPainterDoc* CLSYMDIPainterView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CLSYMDIPainterDoc)));
	return (CLSYMDIPainterDoc*)m_pDocument;
}
#endif //_DEBUG


// CLSYMDIPainterView 메시지 처리기


void CLSYMDIPainterView::OnLButtonDown(UINT nFlags, CPoint point)
{
	do
	{
		m_bCursorInScreen = true;
		m_bDrawing = true;
		m_ptdStart.m_f64X = point.x;
		m_ptdStart.m_f64Y = point.y;
		m_ptdStart.m_i32LineThickness = m_i32LineThickness;
		m_ptdStart.m_sLineColor = m_sLineColorPen;
		m_ptdStart = ConvertCanvasToReal(m_ptdStart);
		m_ptdEnd = m_ptdStart;

		m_vctF64Temp.push_back(m_ptdStart);
		SetCapture();

		if(m_bModificated == false)
		{
			m_bModificated = true;

			UpdateFileName();
			UpdateViewData();
		}

		Invalidate(false);
	}
	while(false);

	CView::OnLButtonDown(nFlags, point);
}


void CLSYMDIPainterView::OnLButtonUp(UINT nFlags, CPoint point)
{
	do
	{
		if(m_bDrawing == true)
		{
			m_bDrawing = false;

			m_vct2F64Point.push_back(m_vctF64Temp);
			m_vctF64Temp.clear();
			ReleaseCapture();
			Invalidate(false);
		}
	}
	while(false);

	CView::OnLButtonUp(nFlags, point);
}


void CLSYMDIPainterView::OnMouseMove(UINT nFlags, CPoint point)
{
	CPointF64 ptdReal(0,0), ptdCanvas;

	do
	{
		if(m_bWheelClicked == true)
		{
			m_ptdOffset.m_f64X = (point.x - m_ptdPivot.m_f64X) / m_f64ZoomScale;
			m_ptdOffset.m_f64Y = (point.y - m_ptdPivot.m_f64Y) / m_f64ZoomScale;

			Invalidate(false);
		}

		if(m_bDrawing == true && m_bWheelClicked == false)
		{
			if(GetCapture() == this)
			{
				if((int32_t)m_ptdStart.m_f64X != point.x || (int32_t)m_ptdStart.m_f64Y != point.y)
				{
					if(m_bModificated == false)
					{
						m_bModificated = true;

						UpdateFileName();
					}

					if(m_bCursorInScreen == false)
					{
						m_bCursorInScreen = true;
						m_ptdStart.m_f64X = point.x;
						m_ptdStart.m_f64Y = point.y;
						m_ptdStart.m_i32LineThickness = m_i32LineThickness;
						m_ptdStart.m_sLineColor = m_sLineColorPen;
						m_ptdStart = ConvertCanvasToReal(m_ptdStart);
					}

					m_ptdEnd.m_f64X = point.x;
					m_ptdEnd.m_f64Y = point.y;
					m_ptdEnd.m_i32LineThickness = m_i32LineThickness;
					m_ptdEnd.m_sLineColor = m_sLineColorPen;
					m_ptdEnd = ConvertCanvasToReal(m_ptdEnd);

					m_vctF64Temp.push_back(m_ptdEnd);
					Invalidate(false);
				}
			}
			else
			{
				if(m_bCursorInScreen == true)
				{
					m_bCursorInScreen = false;

					m_vct2F64Point.push_back(m_vctF64Temp);
					m_vctF64Temp.clear();
				}
			}
		}
	}
	while(false);

	CView::OnMouseMove(nFlags, point);
}


void CLSYMDIPainterView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	double f64DeltaX, f64DeltaY;
	CRect rtWnd;
	CMainFrame* pMfTemp = nullptr;
	LSYMDIPainterFormView* pFormView = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		if(pMfTemp->GetActiveWindow() == NULL)
			break;

		GetWindowRect(&rtWnd);

		m_ptdScreenCenter.m_f64X = (double)rtWnd.Width() / 2;
		m_ptdScreenCenter.m_f64Y = (double)rtWnd.Height() / 2;

		if(m_bInitialized == false)
		{
			m_ptdPrevScreenCenter = m_ptdScreenCenter;
			m_bResize = true;
		}
		else
		{
			f64DeltaX = m_ptdScreenCenter.m_f64X - m_ptdPrevScreenCenter.m_f64X;
			f64DeltaY = m_ptdScreenCenter.m_f64Y - m_ptdPrevScreenCenter.m_f64Y;
			m_ptdOffset.m_f64X += f64DeltaX / m_f64ZoomScale;
			m_ptdOffset.m_f64Y += f64DeltaY / m_f64ZoomScale;
			m_ptdPrevScreenCenter = m_ptdScreenCenter;

			Invalidate(false);
		}

		m_i32ViewDataUpdateCnt++;

		if(m_i32ViewDataUpdateCnt > 20)
		{
			m_i32ViewDataUpdateCnt = 0;

			UpdateViewData();
		}

		pFormView = (LSYMDIPainterFormView*)pMfTemp->GetFormView();

		if(pFormView)
			pFormView->RedrawScrollbar(true);
	}
	while(false);
}


BOOL CLSYMDIPainterView::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	double f64ZoomScale, f64DeltaX, f64DeltaY;
	CPointF64 ptdZoomPt, ptdReal(0,0), ptdCanvas;

	do
	{
		ScreenToClient(&pt);

		if(zDelta > 0) //zoom in
			f64ZoomScale = 1.5;
		else           //zoom out
			f64ZoomScale = 0.7;

		if(m_f64ZoomScale * f64ZoomScale < 0.00001)
		{
			if(m_bMinZoom == false)
			{
				f64ZoomScale = 0.00001 / m_f64ZoomScale;
				m_f64ZoomScale = 0.00001;
				m_bMinZoom = true;
			}
			else
				break;
		}
		else if(m_f64ZoomScale * f64ZoomScale > 100000)
		{
			if(m_bMaxZoom == false)
			{
				f64ZoomScale = 100000 / m_f64ZoomScale;
				m_f64ZoomScale = 100000;
				m_bMaxZoom = true;
			}
			else
				break;
		}
		else
		{
			m_f64ZoomScale *= f64ZoomScale;
			m_bMinZoom = false;
			m_bMaxZoom = false;
		}

		ptdZoomPt = pt;

		m_vctF64ZoomScale.push_back(f64ZoomScale);
		m_vctF64ZoomPoint.push_back(ptdZoomPt);

		f64DeltaX = m_ptdPivot.m_f64X - ptdZoomPt.m_f64X; //pivot 처리
		f64DeltaY = m_ptdPivot.m_f64Y - ptdZoomPt.m_f64Y;
		m_ptdPivot.m_f64X = ptdZoomPt.m_f64X + f64DeltaX * f64ZoomScale;
		m_ptdPivot.m_f64Y = ptdZoomPt.m_f64Y + f64DeltaY * f64ZoomScale;

		UpdateViewData();
		Invalidate(false);
	}
	while(false);

	return CView::OnMouseWheel(nFlags, zDelta, pt);
}


void CLSYMDIPainterView::OnMButtonDown(UINT nFlags, CPoint point)
{
	do
	{
		m_bWheelClicked = true;
		m_ptdPivot.m_f64X = point.x - m_ptdOffset.m_f64X * m_f64ZoomScale;
		m_ptdPivot.m_f64Y = point.y - m_ptdOffset.m_f64Y * m_f64ZoomScale;

		SetCapture();
	}
	while(false);

	CView::OnMButtonDown(nFlags, point);
}


void CLSYMDIPainterView::OnMButtonUp(UINT nFlags, CPoint point)
{
	do
	{
		m_bWheelClicked = false;

		if(m_bDrawing == false)
			ReleaseCapture();

		UpdateViewData();
	}
	while(false);

	CView::OnMButtonUp(nFlags, point);
}


bool CLSYMDIPainterView::DrawLine(CPointF64& ptdStart, CPointF64& ptdEnd, CDC* pDC, CRect& rtWnd)
{
	CPen* pPenOld = nullptr;
	bool bReturn = false;

	do
	{
		if(!pDC)
			break;

		if(FindInScreenPoint(ptdStart, ptdEnd, rtWnd) == true)
		{
			m_penCurrent.CreatePen(PS_SOLID, ptdEnd.m_i32LineThickness, ptdEnd.m_sLineColor);

			pPenOld = pDC->SelectObject(&m_penCurrent);

			pDC->MoveTo(ptdStart);
			pDC->LineTo(ptdEnd);
			pDC->SelectObject(pPenOld);
			m_penCurrent.DeleteObject();
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::ReDrawLines(CDC* pDc)
{
	bool bReturn = false;
	CDC dcMem;
	CBitmap* pBtmOld = nullptr;
	CRect rtWnd;
	CPointF64 ptdPrint;

	do
	{
		if(!pDc)
			break;

		GetWindowRect(rtWnd); //double buffering
		m_btmMemMap.DeleteObject();
		m_btmMemMap.CreateCompatibleBitmap(pDc, rtWnd.Width(), rtWnd.Height());
		dcMem.CreateCompatibleDC(pDc);

		pBtmOld = dcMem.SelectObject(&m_btmMemMap);

		if(!pBtmOld)
			break;

		dcMem.PatBlt(0, 0, rtWnd.Width(), rtWnd.Height(), WHITENESS);

		for(uint32_t u32I = 0; u32I < m_vct2F64Point.size(); u32I++) // drawing
		{
			if(m_vct2F64Point[u32I].size() == 0)
				continue;

			ptdPrint = ConvertRealToCanvas(m_vct2F64Point[u32I][0]);

			SetPixel(dcMem, (int32_t)ptdPrint.m_f64X, (int32_t)ptdPrint.m_f64Y, ptdPrint.m_sLineColor);

			for(uint32_t u32J = 0; u32J < m_vct2F64Point[u32I].size() - 1; u32J++)
				DrawLine(ConvertRealToCanvas(m_vct2F64Point[u32I][u32J]), ConvertRealToCanvas(m_vct2F64Point[u32I][u32J + 1]), &dcMem, rtWnd);
		}

		if(m_vctF64Temp.size() > 0)
		{
			ptdPrint = ConvertRealToCanvas(m_vctF64Temp[0]);

			SetPixel(dcMem, (int32_t)ptdPrint.m_f64X, (int32_t)ptdPrint.m_f64Y, ptdPrint.m_sLineColor);

			for(uint32_t u32I = 0; u32I < m_vctF64Temp.size() - 1; u32I++)
				DrawLine(ConvertRealToCanvas(m_vctF64Temp[u32I]), ConvertRealToCanvas(m_vctF64Temp[u32I + 1]), &dcMem, rtWnd);
		}

		pDc->BitBlt(0, 0, rtWnd.Width(), rtWnd.Height(), &dcMem, 0, 0, SRCCOPY);
		dcMem.SelectObject(pBtmOld);
		dcMem.DeleteDC();

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::FindInScreenPoint(CPointF64& ptdPt1, CPointF64& ptdPt2, CRect& rtWnd)
{
	bool bReturn = false;
	double f64Gradient, f64YInterCept, f64X1, f64X2, f64Y1, f64Y2, f64Temp, f64MaxX, f64MinX, f64MaxY, f64MinY;
	int32_t i32Width, i32Height;
	std::vector<std::pair<double, double>> vctBorderPoint{};

	do
	{
		i32Width = rtWnd.Width();
		i32Height = rtWnd.Height();
		f64X1 = ptdPt1.m_f64X;
		f64Y1 = ptdPt1.m_f64Y;
		f64X2 = ptdPt2.m_f64X;
		f64Y2 = ptdPt2.m_f64Y;

		if(f64X1 - f64X2 == 0)
		{
			if(f64X1 < 0 || f64X1 > i32Width)
				break;

			if(f64Y1 < 0)
				ptdPt1.m_f64Y = 0;
			else if(f64Y1 > i32Height)
				ptdPt1.m_f64Y = i32Height;

			if(f64Y2 < 0)
			{
				if(f64Y1 < 0)
					break;

				ptdPt2.m_f64Y = 0;
			}
			else if(f64Y2 > i32Height)
			{
				if(f64Y1 > i32Height)
					break;

				ptdPt2.m_f64Y = i32Height;
			}
		}
		else if(f64Y1 - f64Y2 == 0)
		{
			if(f64Y1 < 0 || f64Y1 > i32Height)
				break;

			if(f64X1 < 0)
				ptdPt1.m_f64X = 0;
			else if(f64X1 > i32Width)
				ptdPt1.m_f64X = i32Width;

			if(f64X2 < 0)
			{
				if(f64X1 < 0)
					break;

				ptdPt2.m_f64X = 0;
			}
			else if(f64X2 > i32Width)
			{
				if(f64X1 > i32Width)
					break;

				ptdPt2.m_f64X = i32Width;
			}
		}
		else
		{
			f64Gradient = (f64Y1 - f64Y2) / (f64X1 - f64X2); // 기울기
			f64YInterCept = f64Y1 - f64Gradient * f64X1; // y절편

			if(f64X1 < f64X2)
			{
				f64MinX = f64X1;
				f64MaxX = f64X2;
			}
			else
			{
				f64MinX = f64X2;
				f64MaxX = f64X1;
			}

			if(f64Y1 < f64Y2)
			{
				f64MinY = f64Y1;
				f64MaxY = f64Y2;
			}
			else
			{
				f64MinY = f64Y2;
				f64MaxY = f64Y1;
			}

			if(f64MinX < 0)
				f64MinX = 0;

			if(f64MaxX > i32Width)
				f64MaxX = (double)i32Width;

			if(f64MinY < 0)
				f64MinY = 0;

			if(f64MaxY > i32Height)
				f64MaxY = (double)i32Height;

			f64Temp = f64YInterCept; // border x = 0

			if(f64Temp > f64MinY && f64Temp < f64MaxY)
				vctBorderPoint.push_back({ 0, f64Temp });

			f64Temp = f64Gradient * i32Width + f64YInterCept; // border x = width

			if(f64Temp > f64MinY && f64Temp < f64MaxY)
				vctBorderPoint.push_back({ (double)i32Width, f64Temp });

			f64Temp = -1 * f64YInterCept / f64Gradient; // border y = 0

			if(f64Temp > f64MinX && f64Temp < f64MaxX)
				vctBorderPoint.push_back({ f64Temp, 0 });

			f64Temp = (i32Height - f64YInterCept) / f64Gradient;// border y = height

			if(f64Temp > f64MinX && f64Temp < f64MaxX)
				vctBorderPoint.push_back({ f64Temp, (double)i32Height });

			if(vctBorderPoint.size() == 0) // both inside or both outside
			{
				if(f64X1 < 0 || f64X1 > i32Width || f64Y1 < 0 || f64Y1 > i32Height) // both outside
					break;
			}
			else if(vctBorderPoint.size() == 1) // one of points is inside
			{
				if(f64X1 < 0 || f64X1 > i32Width || f64Y1 < 0 || f64Y1 > i32Height)
				{
					ptdPt1.m_f64X = vctBorderPoint[0].first;
					ptdPt1.m_f64Y = vctBorderPoint[0].second;
				}
				else
				{
					ptdPt2.m_f64X = vctBorderPoint[0].first;
					ptdPt2.m_f64Y = vctBorderPoint[0].second;
				}
			}
			else // both outside
			{
				if(vctBorderPoint.size() != 2)
					break;

				ptdPt1.m_f64X = vctBorderPoint[0].first;
				ptdPt1.m_f64Y = vctBorderPoint[0].second;
				ptdPt2.m_f64X = vctBorderPoint[1].first;
				ptdPt2.m_f64Y = vctBorderPoint[1].second;
			}
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::OpenColorPicker()
{
	bool bReturn = false;
	INT_PTR intptrMsgboxRes;

	do
	{
		CColorDialog colorDlg(m_sLineColorPen, CC_FULLOPEN | CC_RGBINIT);
		COLORREF sLineColorPrev = m_sLineColorPen;
		ELineColor eResColor = ELineColor_USERDEFINED;

		intptrMsgboxRes = colorDlg.DoModal();

		if(intptrMsgboxRes == IDOK)
		{
			m_sLineColorPen = colorDlg.GetColor();

			if(m_sLineColorPen != sLineColorPrev)
			{
				switch(m_sLineColorPen)
				{
				case RGB(0, 0, 0):
					{
						eResColor = ELineColor_BLACK;
						break;
					}
				case RGB(255, 0, 0):
					{
						eResColor = ELineColor_LIGHTRED;
						break;
					}
				case RGB(0, 255, 0):
					{
						eResColor = ELineColor_LIME;
						break;
					}
				case RGB(0, 0, 255):
					{
						eResColor = ELineColor_BLUE;
						break;
					}
				}
			}

			m_i32LineColorIndex = eResColor;
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::SaveFile()
{
	bool bReturn = false;
	CLSYMDIPainterDoc* pDoc = nullptr;
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pDoc = GetDocument();

		ASSERT_VALID(pDoc);

		if(!pDoc)
			break;

		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		if(pDoc->SaveFile(m_strFilePath) == false)
		{
			AfxMessageBox(_T("Failed to save the file."));

			break;
		}

		m_bModificated = false;
		m_bFileSaved = true;

		pMfTemp->SetFileName(&m_strName, false, (CChildFrame*)GetParent());
		UpdateViewData();

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::SaveFileAs(bool& bSaved)
{
	bool bReturn = false;
	CMainFrame* pMfTemp = nullptr;

	do
	{
		bSaved = false;
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		CFileDialog dlgSave(FALSE, _T("*.flp"), m_strName, OFN_CREATEPROMPT | OFN_OVERWRITEPROMPT, _T("Fourth Logic Paint(*.flp)|*.flp|All Files(*.*)|*.*||"), pMfTemp);

		if(dlgSave.DoModal() == IDOK)
		{
			CString strFilePath = dlgSave.GetPathName();
			CLSYMDIPainterDoc* pDoc = GetDocument();

			ASSERT_VALID(pDoc);

			if(!pDoc)
				break;

			if(pDoc->SaveFile(strFilePath) == false)
			{
				AfxMessageBox(_T("Failed to save the file."));

				break;
			}

			m_strFilePath = strFilePath;
			m_bModificated = false;
			bSaved = true;

			pMfTemp->SetFileName(&dlgSave.GetFileTitle(), false, (CChildFrame*)GetParent());
			UpdateViewData();
			Invalidate();
		};

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::UpdateViewData()
{
	bool bReturn = false;
	CMainFrame* pMfTemp = nullptr;

	do
	{
		GetOffset(m_ptdViewDataOffset);

		m_viewData.m_strName = m_strName;
		m_viewData.m_f64OffsetX = m_ptdViewDataOffset.m_f64X;
		m_viewData.m_f64OffsetY = m_ptdViewDataOffset.m_f64Y;
		m_viewData.m_f64Scale = m_f64ZoomScale;
		m_viewData.m_bModified = m_bModificated;

		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;
	
		pMfTemp->UpdateViewData(m_i32WindowIndex, &m_viewData);

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::InitData(CString* pStrFilePath, bool bOpenFile)
{
	bool bReturn = false;

	do
	{
		if(bOpenFile == true)
		{
			m_bFileSaved = true;
			m_strFilePath = *pStrFilePath;
		}

		m_bModificated = false;
		m_ptdOffset.m_f64X = 0;
		m_ptdOffset.m_f64Y = 0;
		m_bInitialized = true;

		UpdateViewData();
		
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::SetWindowIndex(int32_t i32Index)
{
	bool bReturn = false;

	do
	{
		m_i32WindowIndex = i32Index;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::GetWindowIndex(int32_t& i32Index)
{
	bool bReturn = false;

	do
	{
		i32Index = m_i32WindowIndex;
		bReturn = true;
	}
	while(false);

	return bReturn;
}


bool CLSYMDIPainterView::GetModified(bool& bModified)
{
	bool bReturn = false;

	do
	{
		bModified = m_bModificated;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::GetFileSaved(bool& bFileSaved)
{
	bool bReturn = false;

	do
	{
		bFileSaved = m_bFileSaved;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::GetPointData(std::vector<std::vector<CPointF64>>& vct2PtdData)
{
	bool bReturn = false;
	int32_t i32GroupCount;
	CPointF64 ptdInput;

	do
	{
		i32GroupCount = (int32_t)m_vct2F64Point.size();

		vct2PtdData.resize(i32GroupCount);

		for(uint32_t u32I = 0; u32I < (uint32_t)i32GroupCount; u32I++)
		{
			for(uint32_t u32J = 0; u32J < m_vct2F64Point[u32I].size(); u32J++)
			{
				ptdInput = m_vct2F64Point[u32I][u32J];

				vct2PtdData[u32I].push_back(ptdInput);
			}
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::SetPointData(std::vector<std::vector<CPointF64>>& vct2PtdData)
{
	bool bReturn = false;
	int32_t i32GroupCount;

	do
	{
		i32GroupCount = (int32_t)vct2PtdData.size();

		for(uint32_t u32I = 0; u32I < m_vct2F64Point.size(); u32I++)
			m_vct2F64Point[u32I].clear();

		m_vct2F64Point.clear();
		m_vct2F64Point.resize(i32GroupCount);

		for(uint32_t u32I = 0; u32I < (uint32_t)i32GroupCount; u32I++)
		{
			for(uint32_t u32J = 0; u32J < vct2PtdData[u32I].size(); u32J++)
				m_vct2F64Point[u32I].push_back(vct2PtdData[u32I][u32J]);
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::SetFileName(CString strFileName)
{
	bool bReturn = false;

	do
	{
		m_strName = strFileName;
		m_strUnsavedName = "*";

		m_strUnsavedName.Append(m_strName);

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterView::GetFileName(CString& strFileName)
{
	bool bReturn = false;

	do
	{
		strFileName = m_strName;
		bReturn = true;
	}
	while(false);

	return false;
}

bool CLSYMDIPainterView::UpdateFileName()
{
	CMainFrame* pMfTemp = nullptr;
	CChildFrame* pChildTemp = nullptr;
	bool bReturn = false;
	bool bMaximized, bPrevMaximized;
	CString strTitle, strSubTitle;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		pMfTemp = (CMainFrame*)AfxGetMainWnd();
		pChildTemp = (CChildFrame*)GetParent();

		if(!pChildTemp)
			break;

		if(m_strProgramName.GetLength() == 0)
		{
			CLSYMDIPainterApp* pAppTemp = (CLSYMDIPainterApp*)AfxGetApp();

			if(!pAppTemp)
				break;

			pChildTemp->SetWindowTextW(m_strName);

			m_strProgramName = pAppTemp->m_pszAppName;

			m_strProgramName.Append(L" - ");
		}

		if(!pMfTemp)
			break;

		if(m_bModificated == false)
			strTitle = m_strName;
		else
			strTitle = m_strUnsavedName;

		strSubTitle = strTitle;

		pMfTemp->GetMaximized(bMaximized, bPrevMaximized);

		if(bMaximized == true)
			strSubTitle = L"";

		pMfTemp->SetWindowTextW(m_strProgramName + strTitle);
		pChildTemp->SetWindowTextW(strSubTitle);
		pChildTemp->SetTitle(strTitle);

		bReturn = true;
	}
	while(false);

	return bReturn;
}


CPointF64 CLSYMDIPainterView::ConvertCanvasToReal(CPointF64& ptdInput)
{
	CPointF64 ptdRes = ptdInput;
	CPointF64 ptdZoomPt;
	double f64ZoomScale, f64DeltaX, f64DeltaY;

	do
	{
		if(m_vctF64ZoomScale.size() != m_vctF64ZoomPoint.size())
			break;

		ptdRes.m_f64X -= m_ptdOffset.m_f64X * m_f64ZoomScale;
		ptdRes.m_f64Y -= m_ptdOffset.m_f64Y * m_f64ZoomScale;

		for(int32_t i32I = (int32_t)m_vctF64ZoomPoint.size() - 1; i32I >= 0; i32I--)
		{
			ptdZoomPt = m_vctF64ZoomPoint[i32I];
			f64ZoomScale = m_vctF64ZoomScale[i32I];
			f64DeltaX = ptdRes.m_f64X - ptdZoomPt.m_f64X;
			f64DeltaY = ptdRes.m_f64Y - ptdZoomPt.m_f64Y;
			ptdRes.m_f64X = ptdZoomPt.m_f64X + f64DeltaX / f64ZoomScale;
			ptdRes.m_f64Y = ptdZoomPt.m_f64Y + f64DeltaY / f64ZoomScale;
		}
	}
	while(false);

	return ptdRes;
}


CPointF64 CLSYMDIPainterView::ConvertRealToCanvas(CPointF64& ptdInput)
{
	CPointF64 ptdRes;
	CPointF64 ptdZoomPt;
	double f64ZoomScale, f64DeltaX, f64DeltaY;

	do
	{
		ptdRes = ptdInput;

		if(m_vctF64ZoomScale.size() != m_vctF64ZoomPoint.size())
			break;

		for(uint32_t u32I = 0; u32I < m_vctF64ZoomPoint.size(); u32I++)
		{
			ptdZoomPt = m_vctF64ZoomPoint[u32I];
			f64ZoomScale = m_vctF64ZoomScale[u32I];
			f64DeltaX = ptdRes.m_f64X - ptdZoomPt.m_f64X;
			f64DeltaY = ptdRes.m_f64Y - ptdZoomPt.m_f64Y;
			ptdRes.m_f64X = ptdZoomPt.m_f64X + f64DeltaX * f64ZoomScale;
			ptdRes.m_f64Y = ptdZoomPt.m_f64Y + f64DeltaY * f64ZoomScale;
		}

		ptdRes.m_f64X += m_ptdOffset.m_f64X * m_f64ZoomScale;
		ptdRes.m_f64Y += m_ptdOffset.m_f64Y * m_f64ZoomScale;
	}
	while(false);

	return ptdRes;
}

bool CLSYMDIPainterView::GetOffset(CPointF64& ptdOffset)
{
	bool bReturn = false;
	CPointF64 ptdCanvas, ptdReal;

	do
	{
		ptdReal = (0, 0);
		ptdCanvas = ConvertRealToCanvas(ptdReal);
		ptdOffset.m_f64X = ptdCanvas.m_f64X;
		ptdOffset.m_f64Y = ptdCanvas.m_f64Y;
	}
	while(false);

	return false;
}


void CLSYMDIPainterView::OnUpdateAboutProgram(CCmdUI* pCmdUI)
{
	do
	{
		if(!pCmdUI)
			break;

		pCmdUI->Enable(true);
	}
	while(false);
}


void CLSYMDIPainterView::OnFileSave()
{
	do
	{
		if(m_bFileSaved == true)
			SaveFile();
		else
			SaveFileAs(m_bFileSaved);
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateFileSave(CCmdUI* pCmdUI)
{
	do
	{
		if(!pCmdUI)
			break;

		if(m_bModificated == true)
			pCmdUI->Enable(true);
		else
			pCmdUI->Enable(false);
	}
	while(false);
}


BOOL CLSYMDIPainterView::PreTranslateMessage(MSG* pMsg)
{
	CMenu mnMain;
	CMenu* pMnSub = nullptr;
	CWnd* pWndMain = nullptr;
	CMainFrame* pMfView = nullptr;
	CPoint ptMenu;
	CRect rtMenu;

	do
	{
		if(pMsg->message == WM_SYSKEYDOWN)
		{
			pWndMain = AfxGetMainWnd();

			if(!pWndMain)
				break;

			if(!mnMain.LoadMenu(IDR_MAINFRAME))
				break;

			pWndMain->GetClientRect(&rtMenu);

			switch(pMsg->wParam)
			{
			case 'F':
				{
					pMnSub = mnMain.GetSubMenu(0);

					ptMenu.SetPoint(0, 0);
					break;
				}
			case 'T':
				{
					pMnSub = mnMain.GetSubMenu(1);

					ptMenu.SetPoint(53, 0);
					break;
				}
			case 'A':
				{
					pMnSub = mnMain.GetSubMenu(2);

					ptMenu.SetPoint(104, 0);
					break;
				}
			}

			if(!pMnSub)
				break;

			pWndMain->ClientToScreen(&ptMenu);
			pMnSub->TrackPopupMenu(TPM_LEFTALIGN, ptMenu.x, ptMenu.y, pWndMain);

			if(!m_vctF64Temp.empty())
			{
				m_vct2F64Point.push_back(m_vctF64Temp);
				m_vctF64Temp.clear();
			}
		}
		else if(pMsg->message == WM_KEYDOWN || pMsg->message == WM_SYSKEYDOWN)
		{
			pMfView = (CMainFrame*)(AfxGetMainWnd());

			if(!pMfView)
				break;

			if(GetKeyState(VK_CONTROL) & 0x8000)
			{
				if(GetKeyState(VK_SHIFT) & 0x8000)
				{
					if(pMsg->wParam >= '1' && pMsg->wParam <= '4')
						pMfView->PostMessageW(WM_UPDATE_COMBOBOX_COLOR, pMsg->wParam, pMsg->lParam);
				}
				else
				{
					if(pMsg->wParam == 'S' && m_bModificated == false)
					{
						m_i32ViewDataUpdateCnt++;

						if(m_i32ViewDataUpdateCnt > 10)
						{
							m_i32ViewDataUpdateCnt = 0;

							GetOffset(m_ptdViewDataOffset);

							m_viewData.m_strName = m_strName;
							m_viewData.m_f64OffsetX = m_ptdViewDataOffset.m_f64X;
							m_viewData.m_f64OffsetY = m_ptdViewDataOffset.m_f64Y;
							m_viewData.m_f64Scale = m_f64ZoomScale;
							m_viewData.m_bModified = m_bModificated;
							
							pMfView = (CMainFrame*)(AfxGetMainWnd());

							if(!pMfView)
								break;

							LSYMDIPainterFormView* pFormView = pMfView->GetFormView();

							if(!pFormView)
								break;

							pFormView->PostMessageW(WM_UPDATE_VIEWDATA, (WPARAM)m_i32WindowIndex, reinterpret_cast<LPARAM>(&m_viewData));
						}
					}
					else if(pMsg->wParam >= '1' && pMsg->wParam <= '3')
						pMfView->PostMessageW(WM_UPDATE_COMBOBOX_THICKNESS, pMsg->wParam, pMsg->lParam);
				}
			}
		}
		else if(pMsg->message == WM_LBUTTONDOWN)
		{
			pMfView = (CMainFrame*)(AfxGetMainWnd());

			if(!pMfView)
				break;
			
			pMfView->PostMessageW(WM_UPDATE_TOOLBAR, (WPARAM)TRUE);

			m_viewData.m_bModified = true;

			LSYMDIPainterFormView* pFormView = pMfView->GetFormView();

			if(!pFormView)
				break;

			pFormView->PostMessageW(WM_UPDATE_VIEWDATA, (WPARAM)m_i32WindowIndex, reinterpret_cast<LPARAM>(&m_viewData));
		}

		if(pMsg->message == WM_MOUSEMOVE)
		{
			pMfView = (CMainFrame*)(AfxGetMainWnd());

			if(!pMfView)
				break;

			if(pMsg->wParam == 'S' && m_bModificated == true)
				pMfView->SendMessageW(WM_UPDATE_TOOLBAR, TRUE);

			if(m_bWheelClicked == true || m_bDrawing == true)
			{
				GetOffset(m_ptdViewDataOffset);

				m_viewData.m_strName = m_strName;
				m_viewData.m_f64OffsetX = m_ptdViewDataOffset.m_f64X;
				m_viewData.m_f64OffsetY = m_ptdViewDataOffset.m_f64Y;
				m_viewData.m_f64Scale = m_f64ZoomScale;
				m_viewData.m_bModified = m_bModificated;

				LSYMDIPainterFormView* pFormView = pMfView->GetFormView();

				if(!pFormView)
					break;

				pFormView->PostMessageW(WM_UPDATE_VIEWDATA, (WPARAM)m_i32WindowIndex, reinterpret_cast<LPARAM>(&m_viewData));
			}
		}

		if(m_hAccelTable != NULL)
		{
			if(TranslateAccelerator(m_hWnd, m_hAccelTable, pMsg))
				return TRUE;
		}
	}
	while(false);

	return CView::PreTranslateMessage(pMsg);
}


void CLSYMDIPainterView::OnFileNew()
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


void CLSYMDIPainterView::OnLineThickness1()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		m_i32LineThicknessIndex = ELineThickness_PX1;
		m_i32LineThickness = m_pI32ThicknessValue[m_i32LineThicknessIndex];

		pMfTemp->GetComboBoxLineThickness().SetCurSel(m_i32LineThicknessIndex);
	}
	while(false);
}


void CLSYMDIPainterView::OnLineThickness2()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		m_i32LineThicknessIndex = ELineThickness_PX2;
		m_i32LineThickness = m_pI32ThicknessValue[m_i32LineThicknessIndex];

		pMfTemp->GetComboBoxLineThickness().SetCurSel(m_i32LineThicknessIndex);
	}
	while(false);
}


void CLSYMDIPainterView::OnLineThickness3()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		m_i32LineThicknessIndex = ELineThickness_PX3;
		m_i32LineThickness = m_pI32ThicknessValue[m_i32LineThicknessIndex];

		pMfTemp->GetComboBoxLineThickness().SetCurSel(m_i32LineThicknessIndex);
	}
	while(false);
}

 
void CLSYMDIPainterView::OnColorBlack()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		m_i32LineColorIndex = ELineColor_BLACK;
		m_sLineColorPen = RGB(0, 0, 0);

		pMfTemp->GetComboBoxLineColor().SetCurSel(m_i32LineColorIndex);
	}
	while(false);
}


void CLSYMDIPainterView::OnColorBlue()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		m_i32LineColorIndex = ELineColor_BLUE;
		m_sLineColorPen = RGB(0, 0, 255);

		pMfTemp->GetComboBoxLineColor().SetCurSel(m_i32LineColorIndex);
	}
	while(false);
}


void CLSYMDIPainterView::OnColorLightred()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		m_i32LineColorIndex = ELineColor_LIGHTRED;
		m_sLineColorPen = RGB(255, 0, 0);

		pMfTemp->GetComboBoxLineColor().SetCurSel(m_i32LineColorIndex);
	}
	while(false);
}


void CLSYMDIPainterView::OnColorLime()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		m_i32LineColorIndex = ELineColor_LIME;
		m_sLineColorPen = RGB(0, 255, 0);

		pMfTemp->GetComboBoxLineColor().SetCurSel(m_i32LineColorIndex);
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateLineThickness1(CCmdUI* pCmdUI)
{
	int32_t i32Check = 0;

	do
	{
		if(!pCmdUI)
			break;

		if(m_i32LineThicknessIndex == ELineThickness_PX1)
			i32Check = 1;

		pCmdUI->SetCheck(i32Check);
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateLineThickness2(CCmdUI* pCmdUI)
{
	int32_t i32Check = 0;

	do
	{
		if(!pCmdUI)
			break;

		if(m_i32LineThicknessIndex == ELineThickness_PX2)
			i32Check = 1;

		pCmdUI->SetCheck(i32Check);
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateLineThickness3(CCmdUI* pCmdUI)
{
	int32_t i32Check = 0;

	do
	{
		if(!pCmdUI)
			break;

		if(m_i32LineThicknessIndex == ELineThickness_PX3)
			i32Check = 1;

		pCmdUI->SetCheck(i32Check);
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateColorBlack(CCmdUI* pCmdUI)
{
	int32_t i32Check = 0;

	do
	{
		if(!pCmdUI)
			break;

		if(m_i32LineColorIndex == ELineColor_BLACK)
			i32Check = 1;

		pCmdUI->SetCheck(i32Check);
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateColorBlue(CCmdUI* pCmdUI)
{
	int32_t i32Check = 0;

	do
	{
		if(!pCmdUI)
			break;

		if(m_i32LineColorIndex == ELineColor_BLUE)
			i32Check = 1;

		pCmdUI->SetCheck(i32Check);
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateColorLightred(CCmdUI* pCmdUI)
{
	int32_t i32Check = 0;

	do
	{
		if(!pCmdUI)
			break;

		if(m_i32LineColorIndex == ELineColor_LIGHTRED)
			i32Check = 1;

		pCmdUI->SetCheck(i32Check);
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateColorLime(CCmdUI* pCmdUI)
{
	int32_t i32Check = 0;

	do
	{
		if(!pCmdUI)
			break;

		if(m_i32LineColorIndex == ELineColor_LIME)
			i32Check = 1;

		pCmdUI->SetCheck(i32Check);
	}
	while(false);
}


void CLSYMDIPainterView::OnColorUserDefined()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		pMfTemp->GetComboBoxLineColor().SetCurSel(ELineColor_USERDEFINED);
		OpenColorPicker();
		pMfTemp->GetComboBoxLineColor().SetCurSel(m_i32LineColorIndex);
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateColorUserDefined(CCmdUI* pCmdUI)
{
	int32_t i32Check = 0;

	do
	{
		if(!pCmdUI)
			break;

		if(m_i32LineColorIndex == ELineColor_USERDEFINED)
			i32Check = 1;

		pCmdUI->SetCheck(i32Check);
	}
	while(false);
}


void CLSYMDIPainterView::OnContextMenu(CWnd* pWnd, CPoint point)
{
	CMenu mnPopup;
	CMenu* pMnTemp = nullptr;
	CMainFrame* pMfTemp = nullptr;
	bool bFormViewExist;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		mnPopup.LoadMenuW(IDR_POPUP);
		
		pMnTemp = mnPopup.GetSubMenu(0);

		if(!pMnTemp)
			break;

		if(m_bModificated == false)
			pMnTemp->EnableMenuItem(ID_FILE_SAVE, MF_GRAYED);

		pMfTemp->IsFormViewExist(bFormViewExist);

		if(bFormViewExist == true)
			pMnTemp->EnableMenuItem(ID_INFORMATION_NEW, MF_GRAYED);

		if(m_i32LineColorIndex >= m_i32ColorArrLength || m_i32LineThicknessIndex >= m_i32ThicknessArrLength)
			break;

		pMnTemp->CheckMenuItem(m_pI32ThicknessID[m_i32LineThicknessIndex], MF_BYCOMMAND | MF_CHECKED);
		pMnTemp->CheckMenuItem(m_pI32ColorID[m_i32LineColorIndex], MF_BYCOMMAND | MF_CHECKED);
		pMnTemp->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this);

		if(m_vctF64Temp.size() > 0)
		{
			m_vct2F64Point.push_back(m_vctF64Temp);
			m_vctF64Temp.clear();
		}
	}
	while(false);
}


void CLSYMDIPainterView::OnUpdateFileClose(CCmdUI* pCmdUI)
{
	do
	{
		if(!pCmdUI)
			break;

		pCmdUI->Enable(true);
	}
	while(false);
}


void CLSYMDIPainterView::OnCbnSelchangeLineThickness()
{
	int32_t i32SelectedIndex;
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		i32SelectedIndex = pMfTemp->GetComboBoxLineThickness().GetCurSel();
		m_i32LineThicknessIndex = i32SelectedIndex;
		m_i32LineThickness = m_pI32ThicknessValue[m_i32LineThicknessIndex];
	}
	while(false);
}


void CLSYMDIPainterView::OnCbnSelchangeLineColor()
{
	int32_t i32SelectedIndex;
	CMainFrame* pMfTemp = nullptr;
	CComboBox cbbTemp;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		i32SelectedIndex = pMfTemp->GetComboBoxLineColor().GetCurSel();

		if(i32SelectedIndex == ELineColor_USERDEFINED)
		{
			pMfTemp->GetComboBoxLineColor().SetCurSel(i32SelectedIndex);
			OpenColorPicker();
			pMfTemp->GetComboBoxLineColor().SetCurSel(m_i32LineColorIndex);
		}
		else
		{
			if(i32SelectedIndex >= m_i32ThicknessArrLength)
				break;

			m_i32LineColorIndex = i32SelectedIndex;
			m_sLineColorPen = m_pSLineColorValue[m_i32LineColorIndex];
		}
	}
	while(false);
}


void CLSYMDIPainterView::OnFileClose()
{
	CChildFrame* pChildFrm = nullptr;

	do
	{
		pChildFrm = (CChildFrame*)GetParent();

		if(!pChildFrm)
			break;

		pChildFrm->OnClose();
	}
	while(false);
}


void CLSYMDIPainterView::OnFileSaveAs()
{
	do
	{
		SaveFileAs(m_bFileSaved);
	}
	while(false);
}

void CLSYMDIPainterView::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	CView::OnActivateView(bActivate, pActivateView, pDeactiveView);

	do
	{
		if(bActivate)
		{
			CMainFrame* pMfTemp = (CMainFrame*)AfxGetMainWnd();

			if(!pMfTemp)
				break;
			
			UpdateFileName();
			pMfTemp->OnUpdateComboboxThickness((WPARAM)(m_i32LineThicknessIndex + 49), 0);
			pMfTemp->OnUpdateComboboxColor((WPARAM)(m_i32LineColorIndex + 49), 0);
			pMfTemp->SetInfoViewActivated(false);
		}
	}
	while(false);
}


void CLSYMDIPainterView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	do
	{
		CChildFrame* pChildTemp = (CChildFrame*)GetParent();
		CLSYMDIPainterApp* pAppTemp = (CLSYMDIPainterApp*)AfxGetApp();

		if(!pChildTemp || !pAppTemp)
			break;

		pChildTemp->SetWindowTextW(m_strName);

		m_strProgramName = pAppTemp->m_pszAppName;

		m_strProgramName.Append(L" - ");
	} 
	while(false);
}


void CLSYMDIPainterView::OnFileOpen()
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


BOOL CLSYMDIPainterView::OnEraseBkgnd(CDC* pDC)
{
	BOOL bReturn = FALSE;

	return bReturn;
}


void CLSYMDIPainterView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	do
	{
		m_bCursorInScreen = true;
		m_bDrawing = true;
		m_ptdStart.m_f64X = point.x;
		m_ptdStart.m_f64Y = point.y;
		m_ptdStart.m_i32LineThickness = m_i32LineThickness;
		m_ptdStart.m_sLineColor = m_sLineColorPen;
		m_ptdStart = ConvertCanvasToReal(m_ptdStart);
		m_ptdEnd = m_ptdStart;

		m_vctF64Temp.push_back(m_ptdStart);
		SetCapture();

		if(m_bModificated == false)
		{
			m_bModificated = true;

			UpdateFileName();
		}

		Invalidate(false);
	}
	while(false);

	CView::OnLButtonDblClk(nFlags, point);
}


void CLSYMDIPainterView::OnInformationNew()
{
	CMainFrame* pMfTemp = nullptr;

	do
	{
		pMfTemp = (CMainFrame*)AfxGetMainWnd();

		if(!pMfTemp)
			break;

		pMfTemp->OnInformationNew();
	}
	while(false);
}
