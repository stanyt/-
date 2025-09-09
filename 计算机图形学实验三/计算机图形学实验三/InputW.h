#pragma once
#include "afxdialogex.h"

#include "计算机图形学实验三Doc.h"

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
	struct Point {
		float x; float y;
	};
	CEdit offsetx;
	CEdit offsety;
	CEdit RotatePoint;
	CEdit angle;
	CEdit ScaleX;
	CEdit ScaleY;
	Point rotatePoint;
	float offsetX, offsetY, rotateAngle, scaleX, scaleY;
	bool finishInput;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButton1();
	C计算机图形学实验三Doc* pDoc;
};
