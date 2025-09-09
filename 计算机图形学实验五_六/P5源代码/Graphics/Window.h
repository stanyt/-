#pragma once
#include "afxdialogex.h"

#include"afxcolorbutton.h"
// Window 对话框

class Window : public CDialogEx
{
	DECLARE_DYNAMIC(Window)

public:
	Window(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~Window();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CMFCColorButton ColorBtn;

};
