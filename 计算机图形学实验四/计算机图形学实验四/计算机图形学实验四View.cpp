
// 计算机图形学实验四View.cpp: C计算机图形学实验四View 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "计算机图形学实验四.h"
#endif

#include "计算机图形学实验四Doc.h"
#include "计算机图形学实验四View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// C计算机图形学实验四View

IMPLEMENT_DYNCREATE(C计算机图形学实验四View, CView)

BEGIN_MESSAGE_MAP(C计算机图形学实验四View, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_COMMAND(ID_32771, &C计算机图形学实验四View::OnInput)
END_MESSAGE_MAP()

// C计算机图形学实验四View 构造/析构

C计算机图形学实验四View::C计算机图形学实验四View() noexcept
{
	// TODO: 在此处添加构造代码
	nCtrPs = 0;
	m = nCtrPs;
	inputW = new InputW();
}

C计算机图形学实验四View::~C计算机图形学实验四View()
{
}

BOOL C计算机图形学实验四View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CView::PreCreateWindow(cs);
}

// C计算机图形学实验四View 绘图

void C计算机图形学实验四View::OnDraw(CDC* pDC)
{
	C计算机图形学实验四Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	drawPolygon(pDC, pCtrPs, nCtrPs);
	drawBezier(pDC, curve, m);

	//sprintf_s(DEbug, "控制点数目%d\n采样点数目%d\n起点(%d,%d)\n终点(%d,%d)", inputW->CtrlNum,inputW->SampleNum,inputW->X,inputW->Y,inputW->EX,inputW->EY);
	//if(nCtrPs>1) sprintf_s(DEbug, "起点(%d,%d)\n终点(%d,%d)", pCtrPs[0].x,pCtrPs[0].y,pCtrPs[nCtrPs-1].x,pCtrPs[nCtrPs-1].y);
	//pDC->TextOutW(100, 100, CString(DEbug));
	// TODO: 在此处为本机数据添加绘制代码
}


// C计算机图形学实验四View 打印

BOOL C计算机图形学实验四View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void C计算机图形学实验四View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void C计算机图形学实验四View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}


// C计算机图形学实验四View 诊断

#ifdef _DEBUG
void C计算机图形学实验四View::AssertValid() const
{
	CView::AssertValid();
}

void C计算机图形学实验四View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

C计算机图形学实验四Doc* C计算机图形学实验四View::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(C计算机图形学实验四Doc)));
	return (C计算机图形学实验四Doc*)m_pDocument;
}
#endif //_DEBUG


// C计算机图形学实验四View 消息处理程序


void C计算机图形学实验四View::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (pCtrPs == NULL) pCtrPs = new MyPoint[100]();
	pCtrPs[nCtrPs].x = point.x;
	pCtrPs[nCtrPs++].y = point.y;

	Invalidate(true);
	CView::OnLButtonDown(nFlags, point);
}


void C计算机图形学实验四View::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	delete[]pCtrPs;
	pCtrPs = NULL;
	nCtrPs = 0;
	m = 0;
	Invalidate(true);
	CView::OnRButtonDown(nFlags, point);
}


void C计算机图形学实验四View::OnInput()
{
	if (inputW->DoModal() == IDOK) {
		if (pCtrPs == NULL) pCtrPs = new MyPoint[inputW->CtrlNum]();
		else { delete[]pCtrPs; pCtrPs = new MyPoint[inputW->CtrlNum]();}
		nCtrPs = inputW->CtrlNum;
		pCtrPs[0].x = inputW->X;
		pCtrPs[0].y = inputW->Y;
		pCtrPs[inputW->CtrlNum-1].x = inputW->EX;
		pCtrPs[inputW->CtrlNum-1].y = inputW->EY;
		m = inputW->SampleNum;
		//随机生成中间控制点
		int ex= (inputW->EX-inputW->X)/(inputW->CtrlNum-1), ey= (inputW->EY - inputW->Y) / (inputW->CtrlNum - 1);
		for (int i = 1; i < inputW->CtrlNum - 1; ++i) {
			if (i % 2 == 0) { pCtrPs[i].x = pCtrPs[i - 1].x + ex; 
			pCtrPs[i].y = pCtrPs[i - 1].y -ey; }
			else{ pCtrPs[i].x = pCtrPs[i - 1].x + ex; 
			pCtrPs[i].y = pCtrPs[i - 1].y + ey*2; }
		}
		Invalidate(true);
	}
}
