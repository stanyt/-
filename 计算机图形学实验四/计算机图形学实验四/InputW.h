#pragma once
#include "afxdialogex.h"


// InputW 对话框

class InputW : public CDialogEx
{
	DECLARE_DYNAMIC(InputW)

public:
	InputW(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~InputW();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:


	int CtrlNum;
	int SampleNum;
	int X;
	int Y;
	int EX;
	int EY;
};
