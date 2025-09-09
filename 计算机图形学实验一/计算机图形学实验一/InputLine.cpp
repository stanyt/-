// InputLine.cpp: 实现文件
//

#include "pch.h"
#include "计算机图形学实验一.h"
#include "计算机图形学实验一Doc.h"
#include "afxdialogex.h"
#include "InputLine.h"

// InputLine 对话框

IMPLEMENT_DYNAMIC(InputLine, CDialogEx)

InputLine::InputLine(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOGINL, pParent)
{

}

InputLine::~InputLine()
{
}

void InputLine::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, LineBeginPnt);
	DDX_Control(pDX, IDC_EDIT2, LineEndPnt);
}


BEGIN_MESSAGE_MAP(InputLine, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &InputLine::OnBnClickedButton1)
END_MESSAGE_MAP()


// InputLine 消息处理程序


void InputLine::OnBnClickedButton1()
{
	//TODO:获取坐标，画线
	CString p0, p1;
	int x0, y0, x1, y1;
	GetDlgItem(IDC_EDIT1)->GetWindowTextW(p0);
	GetDlgItem(IDC_EDIT2)->GetWindowTextW(p1);
	USES_CONVERSION;
	if (p0.IsEmpty() || p1.IsEmpty()) {
		AfxMessageBox(_T("aaa"));
		//DestroyWindow();
		return;
	}
	sscanf_s(T2A(p0), "%d,%d", &x0, &y0);
	sscanf_s(T2A(p1), "%d,%d", &x1, &y1);
	C计算机图形学实验一Doc* parent = NULL;
	//C计算机图形学实验一App* parent = (C计算机图形学实验一App*)theData;
	 //parent->m_x0s.push_back(x0);
	//m_y0s.push_back(y0);
	//m_x1s.push_back(x1);
	//m_y1s.push_back(y1);
	//drawModes.push_back(Mode::BRHL);
	Invalidate(true);
	DestroyWindow();
}
