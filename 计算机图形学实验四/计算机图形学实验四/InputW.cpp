// InputW.cpp: 实现文件
//

#include "pch.h"
#include "计算机图形学实验四.h"
#include "afxdialogex.h"
#include "InputW.h"


// InputW 对话框

IMPLEMENT_DYNAMIC(InputW, CDialogEx)

InputW::InputW(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG1, pParent)
{

}

InputW::~InputW()
{
}

void InputW::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);


	DDX_Text(pDX, IDC_EDIT1, CtrlNum);
	DDX_Text(pDX, IDC_EDIT2, SampleNum);
	DDX_Text(pDX, IDC_EDIT3, X);
	DDX_Text(pDX, IDC_EDIT5, Y);
	DDX_Text(pDX, IDC_EDIT4, EX);
	DDX_Text(pDX, IDC_EDIT6, EY);
}


BEGIN_MESSAGE_MAP(InputW, CDialogEx)
END_MESSAGE_MAP()


// InputW 消息处理程序
