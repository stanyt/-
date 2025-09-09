// Window.cpp: 实现文件
//
#include "stdafx.h"
//#include "pch.h"
#include "Graphics.h"
#include "afxdialogex.h"
#include "Window.h"


// Window 对话框

IMPLEMENT_DYNAMIC(Window, CDialogEx)

Window::Window(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG1, pParent)
{

}

Window::~Window()
{
}

void Window::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON1, ColorBtn);
}


BEGIN_MESSAGE_MAP(Window, CDialogEx)
END_MESSAGE_MAP()


// Window 消息处理程序
