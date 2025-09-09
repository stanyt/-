// InputW.cpp: 实现文件
//

#include "pch.h"
#include "计算机图形学实验三.h"
#include "afxdialogex.h"
#include "InputW.h"
#include<strstream>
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
	DDX_Control(pDX, IDC_EDIT2, offsetx);
	DDX_Control(pDX, IDC_EDIT3, offsety);
	DDX_Control(pDX, IDC_EDIT4, RotatePoint);
	DDX_Control(pDX, IDC_EDIT6, angle);
	DDX_Control(pDX, IDC_EDIT5, ScaleX);
	DDX_Control(pDX, IDC_EDIT7, ScaleY);
}


BEGIN_MESSAGE_MAP(InputW, CDialogEx)
	ON_BN_CLICKED(IDOK, &InputW::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BUTTON1, &InputW::OnBnClickedButton1)
END_MESSAGE_MAP()


// InputW 消息处理程序


void InputW::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	finishInput = true;
	CString s;
	offsetx.GetWindowTextW(s);
	USES_CONVERSION;
	sscanf_s((char*)T2A(s), "%f", &offsetX);
	offsety.GetWindowTextW(s);
	sscanf_s((char*)T2A(s), "%f", &offsetY);
	angle.GetWindowTextW(s);
	sscanf_s((char*)T2A(s), "%f", &rotateAngle);
	RotatePoint.GetWindowTextW(s);
	sscanf_s((char*)T2A(s), "%f,%f", &rotatePoint.x,&rotatePoint.y);

	ScaleX.GetWindowTextW(s);
	sscanf_s((char*)T2A(s), "%f", &scaleX);
	ScaleY.GetWindowTextW(s);
	sscanf_s((char*)T2A(s), "%f", &scaleY);
	this->CloseWindow();
	CDialogEx::OnOK();
}


void InputW::OnBnClickedButton1()
{
	char str[20];
	if (pDoc->myobj.Pnts) {
		pDoc->myobj.mid_x = 0;
		pDoc->myobj.mid_y = 0;
		for (int i = 0; i < pDoc->myobj.Pnts; ++i) {
			pDoc->myobj.mid_x += pDoc->myobj.Vertexs[i].x;
			pDoc->myobj.mid_y += pDoc->myobj.Vertexs[i].y;
		}
		pDoc->myobj.mid_x /= pDoc->myobj.Pnts;
		pDoc->myobj.mid_y /= pDoc->myobj.Pnts;
	}
//	CRect rect_t;

//	GetParentFrame()->GetClientRect(rect_t);
	sprintf_s(str, "%d,%d", (int)pDoc->myobj.mid_x, (int)pDoc->myobj.mid_y);
	RotatePoint.SetWindowTextW(CString(str));
}
