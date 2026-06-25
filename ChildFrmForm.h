#pragma once


// ChildFrmForm 프레임

class LSYMDIPainterFormView;

class ChildFrmForm : public CMDIChildWnd
{
	DECLARE_DYNCREATE(ChildFrmForm)
protected:
	ChildFrmForm();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~ChildFrmForm();

protected:
	DECLARE_MESSAGE_MAP()

public:
	bool SetTitle(CString& strName);
	bool UpdateTitle(bool bMaximized);

public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

public:
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);

private:
	CString& m_strName;
public:
	afx_msg void OnNcLButtonUp(UINT nHitTest, CPoint point);
};


