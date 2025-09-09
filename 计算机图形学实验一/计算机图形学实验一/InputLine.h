#pragma once
#include "afxdialogex.h"


// InputLine 对话框

class InputLine : public CDialogEx
{
	DECLARE_DYNAMIC(InputLine)

public:
	InputLine(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~InputLine();
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOGINL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CEdit LineBeginPnt;
	CEdit LineEndPnt;
	afx_msg void OnBnClickedButton1();
};
