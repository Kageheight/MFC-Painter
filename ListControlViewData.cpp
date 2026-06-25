// CListControlViewData.cpp: 구현 파일
//

#include "pch.h"
#include "LSYMDIPainter.h"
#include "ListControlViewData.h"
#include "LSYMDIPainterFormView.h"


// CListControlViewData

IMPLEMENT_DYNAMIC(CListControlViewData, CListCtrl)

CListControlViewData::CListControlViewData()
{
}

CListControlViewData::~CListControlViewData()
{
}


BEGIN_MESSAGE_MAP(CListControlViewData, CListCtrl)
	ON_WM_MOUSEWHEEL()
	ON_NOTIFY_REFLECT(LVN_ITEMCHANGING, &CListControlViewData::OnLvnItemchanging)
	ON_WM_LBUTTONDOWN()
	ON_WM_ERASEBKGND()    
    ON_WM_NCCALCSIZE()
    ON_WM_NCPAINT()
END_MESSAGE_MAP()


// CListControlViewData 메시지 처리기

BOOL CListControlViewData::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	LSYMDIPainterFormView* pFormView = nullptr;

	do
	{
		pFormView = (LSYMDIPainterFormView*)GetParent();

		if(!pFormView)
			break;

		pFormView->OnMouseWheel(nFlags, zDelta, pt);
	}
	while(false);

	return CListCtrl::OnMouseWheel(nFlags, zDelta, pt);
}

void CListControlViewData::OnLvnItemchanging(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV;

	do
	{
		pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

		if(!pNMLV)
			break;

		if((pNMLV->uChanged & LVIF_STATE) && (pNMLV->uNewState & LVNI_SELECTED))
			*pResult = 1;
		else
			*pResult = 0;
	}
	while(false);
}

void CListControlViewData::OnLButtonDown(UINT nFlags, CPoint point)
{
	LSYMDIPainterFormView* pViewTemp = nullptr;

	do
	{
		pViewTemp = (LSYMDIPainterFormView*)GetParent();

		if(!pViewTemp)
			break;

		pViewTemp->OnLButtonDown(nFlags, point);
	}
	while(false);

	CListCtrl::OnLButtonDown(nFlags, point);
}


BOOL CListControlViewData::OnEraseBkgnd(CDC* pDC)
{
    CBrush brTemp;
    CRect rtClip, rtHead, rtItems;
    int32_t i32Height;
    int32_t i32Items;
    CHeaderCtrl* pHcTemp = nullptr;

    do
    {
        i32Height = 0;
        i32Items = GetItemCount();

        GetClientRect(&rtClip);

        pHcTemp = GetHeaderCtrl();

        if(!pHcTemp)
            break;

        pHcTemp->GetWindowRect(&rtHead);

        i32Height = rtHead.Height();
        rtClip.top += i32Height;

        if(i32Items > 0)
        {
            CPoint ptItem;
            CRect rtItem;

            GetItemRect(i32Items - 1, &rtItem, LVIR_BOUNDS);
            GetItemPosition(i32Items - 1, &ptItem);

            rtItems.top = rtClip.top;
            rtItems.left = ptItem.x;
            rtItems.right = rtItem.right;
            rtItems.bottom = rtItem.bottom;

            if(GetExtendedStyle() & LVS_EX_CHECKBOXES)
                rtItems.left -= GetSystemMetrics(SM_CXEDGE) + 16;
        }

        brTemp.CreateSolidBrush(GetBkColor());

        if(rtItems.IsRectEmpty())
            pDC->FillRect(rtClip, &brTemp);
        else
        {
            if(rtItems.left > rtClip.left)
                pDC->FillRect(CRect(0, rtClip.top, rtItems.left, rtClip.bottom), &brTemp);

            if(rtItems.bottom < rtClip.bottom)
                pDC->FillRect(CRect(0, rtItems.bottom, rtClip.right, rtClip.bottom), &brTemp);

            if(rtItems.right < rtClip.right)
                pDC->FillRect(CRect(rtItems.right, rtClip.top, rtClip.right, rtClip.bottom), &brTemp);
        }
    }
    while(false);
    
    return TRUE;
}


void CListControlViewData::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp)
{
    do
    {
        lpncsp->rgrc[0].top -= 1;
    }
    while(false);

    CListCtrl::OnNcCalcSize(bCalcValidRects, lpncsp);
}
