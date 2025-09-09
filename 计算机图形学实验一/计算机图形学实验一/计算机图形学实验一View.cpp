
// 计算机图形学实验一View.cpp: C计算机图形学实验一View 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "计算机图形学实验一.h"
#endif

#include "计算机图形学实验一Doc.h"
#include "计算机图形学实验一View.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include "InputLine.h"

// C计算机图形学实验一View

IMPLEMENT_DYNCREATE(C计算机图形学实验一View, CView)

BEGIN_MESSAGE_MAP(C计算机图形学实验一View, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_COMMAND(ID_DRAWCIRCLE_BRH, &C计算机图形学实验一View::OnDrawcircleBrh)
	ON_COMMAND(ID_DRAWCIRCLE_MIDPNT, &C计算机图形学实验一View::OnDrawcircleMidpnt)
	ON_COMMAND(ID_DRAWLINE_DDA32773, &C计算机图形学实验一View::OnDrawlineDda)
	ON_COMMAND(ID_DRAWLINE_BRH32774, &C计算机图形学实验一View::OnDrawlineBrh)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_COMMAND(ID_DRAWLINE_BRH, &C计算机图形学实验一View::OnDrawlineBrhInput)
	ON_BN_CLICKED(IDOK, &C计算机图形学实验一View::OnBnClickedOk)
END_MESSAGE_MAP()

// C计算机图形学实验一View 构造/析构

C计算机图形学实验一View::C计算机图形学实验一View() noexcept
{
	// TODO: 在此处添加构造代码
	drawingLine = false;
	drawingCircle = false;
	firstClick = true;
}

C计算机图形学实验一View::~C计算机图形学实验一View()
{
}

BOOL C计算机图形学实验一View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CView::PreCreateWindow(cs);
}

// C计算机图形学实验一View 绘图

void C计算机图形学实验一View::OnDraw(CDC* pDC)
{
	C计算机图形学实验一Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	DDALine(pDC, 100, 50, 125, 143, RGB(34, 0, 156));
	DDALine(pDC, 125, 143, 57, 75, RGB(0, 255, 0));
	BRHLine(pDC, 57, 75, 143, 75, RGB(205, 56, 0));
	BRHLine(pDC, 143, 75, 75, 143, RGB(121, 105, 87));
	BRHLine(pDC, 75, 143, 100, 50, RGB(0, 0, 205));
	BRHCircle(pDC, 100, 100, 50, RGB(255, 0, 0));

	for (int i = 0; i < m_x1s.size(); ++i) {
		switch (drawModes[i]) {
		case Mode::DDA:
			DDALine(pDC, m_x0s[i], m_y0s[i], m_x1s[i], m_y1s[i], RGB(i * 11 % 255, i * 101 % 255, i * 231 % 255));	break;
		case Mode::BRHL:
			BRHLine(pDC, m_x0s[i], m_y0s[i], m_x1s[i], m_y1s[i], RGB(i * 11 % 255, i * 101 % 255, i * 231 % 255));	break;
		}
	}
	for (int i = 0; i < m_rs.size(); ++i) {
		switch (CDrawModes[i]) {
		case Mode::MidPntC:
			MidPntCircle(pDC, m_oxs[i], m_oys[i], m_rs[i], RGB(i * 11 % 255, i * 101 % 255, i * 231 % 255));	break;
		case Mode::BRHC:
			BRHCircle(pDC, m_oxs[i], m_oys[i], m_rs[i], RGB(i * 11 % 255, i * 101 % 255, i * 231 % 255));	break;
		}
	}
	int i = 1;
	//绘画临时图形
	if (!firstClick) {
		if (drawingLine) {
			i = m_x1s.size();
			switch (drawModes.back()) {
			case Mode::DDA:
				DDALine(pDC, m_x0s.back(), m_y0s.back(), extrax, extray, RGB(i * 11 % 255, i * 101 % 255, i * 231 % 255));	break;
			case Mode::BRHL:
				BRHLine(pDC, m_x0s.back(), m_y0s.back(), extrax, extray, RGB(i * 11 % 255, i * 101 % 255, i * 231 % 255));	break;
			}
		}
		else if (drawingCircle) {
			i = m_rs.size();
			switch (CDrawModes.back()) {
			case Mode::MidPntC:
				MidPntCircle(pDC, m_oxs.back(), m_oys.back(), (int)sqrt(pow(fabs(extrax - m_oxs.back()), 2) + pow(fabs(extray - m_oys.back()), 2)), RGB(i * 11 % 255, i * 101 % 255, i * 231 % 255));	break;
			case Mode::BRHC:
				BRHCircle(pDC, m_oxs.back(), m_oys.back(), (int)sqrt(pow(fabs(extrax - m_oxs.back()), 2) + pow(fabs(extray - m_oys.back()), 2)), RGB(i * 11 % 255, i * 101 % 255, i * 231 % 255));	break;
			}
		}
	}
}


// C计算机图形学实验一View 打印

BOOL C计算机图形学实验一View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void C计算机图形学实验一View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void C计算机图形学实验一View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}


// C计算机图形学实验一View 诊断

#ifdef _DEBUG
void C计算机图形学实验一View::AssertValid() const
{
	CView::AssertValid();
}

void C计算机图形学实验一View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

C计算机图形学实验一Doc* C计算机图形学实验一View::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(C计算机图形学实验一Doc)));
	return (C计算机图形学实验一Doc*)m_pDocument;
}
#endif //_DEBUG

void C计算机图形学实验一View::DDALine(CDC* pDC, int x0, int y0, int x1, int y1, COLORREF color) {
	double dx, dy, e, x = x0, y = y0;
	dx = x1 - x0;
	dy = y1 - y0;
	e = fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy);
	if (e == 0) return;
	dx /= e;
	dy /= e;
	for (int i = 0; i < e; ++i) {
		pDC->SetPixel(int(x), int(y), color);
		x += dx;
		y += dy;
	}
}
//指定两个直线的端点
void C计算机图形学实验一View::BRHLine(CDC* pDC, int x0, int y0, int x1, int y1, COLORREF color) {
	int dx, dy, p;
	dx = fabs(x1 - x0);
	dy = fabs(y1 - y0);
	if (x1 > x0 && y1 > y0) {
		if (dx > dy) {
			p = 2 * dy - dx;
			for (; x0 <= x1; ++x0) {
				pDC->SetPixel(x0, y0, color);
				if (p >= 0) {
					++y0;
					p += 2 * (dy - dx);
				}
				else {
					p += 2 * dy;
				}
			}
		}
		else {
			p = 2 * dx - dy;
			for (; y0 <= y1; ++y0) {
				pDC->SetPixel(x0, y0, color);
				if (p >= 0) {
					++x0;
					p += 2 * (dx - dy);
				}
				else {
					p += 2 * dx;
				}
			}
		}
	}
	else if (x1 > x0 && y1 <= y0) {
		if (dx > dy) {
			p = 2 * dy - dx;
			for (; x0 <= x1; ++x0) {
				pDC->SetPixel(x0, y0, color);
				if (p >= 0) {
					--y0;
					p += 2 * (dy - dx);
				}
				else {
					p += 2 * dy;
				}
			}
		}
		else {
			p = 2 * dx - dy;
			for (; y0 >= y1; --y0) {
				pDC->SetPixel(x0, y0, color);
				if (p >= 0) {
					++x0;
					p += 2 * (dx - dy);
				}
				else {
					p += 2 * dx;
				}
			}
		}
	}
	else if (x1 <= x0 && y1 > y0) {
		if (dx > dy) {
			p = 2 * dy - dx;
			for (; x0 >= x1; --x0) {
				pDC->SetPixel(x0, y0, color);
				if (p >= 0) {
					++y0;
					p += 2 * (dy - dx);
				}
				else {
					p += 2 * dy;
				}
			}
		}
		else {
			p = 2 * dx - dy;
			for (; y0 <= y1; ++y0) {
				pDC->SetPixel(x0, y0, color);
				if (p >= 0) {
					--x0;
					p += 2 * (dx - dy);
				}
				else {
					p += 2 * dx;
				}
			}
		}
	}
	else if (x1 <= x0 && y1 <= y0) {
		if (dx > dy) {
			p = 2 * dy - dx;
			for (; x0 >= x1; --x0) {
				pDC->SetPixel(x0, y0, color);
				if (p >= 0) {
					--y0;
					p += 2 * (dy - dx);
				}
				else {
					p += 2 * dy;
				}
			}
		}
		else {
			p = 2 * dx - dy;
			for (; y0 >= y1; --y0) {
				pDC->SetPixel(x0, y0, color);
				if (p >= 0) {
					--x0;
					p += 2 * (dx - dy);
				}
				else {
					p += 2 * dx;
				}
			}
		}
	}
}

//指定圆心(y0) 和半径 r ；先把圆心设置为坐标原点，再平移
void C计算机图形学实验一View::MidPntCircle(CDC* pDC, int x0, int y0, int r, COLORREF color) {
	int x = 0, y = r;
	int d = 1 - r;

	pDC->SetPixel(y + x0, x + y0, color);//沿45度角对称
	pDC->SetPixel(-y + x0, -x + y0, color);//沿原点对称
	pDC->SetPixel(-y + x0, x + y0, color);//沿y轴对称
	pDC->SetPixel(y + x0, -x + y0, color);//沿x轴对称
	pDC->SetPixel(x + x0, y + y0, color);
	pDC->SetPixel(-x + x0, -y + y0, color);//沿原点对称
	pDC->SetPixel(-x + x0, y + y0, color);//沿y轴对称
	pDC->SetPixel(x + x0, -y + y0, color);//沿x轴对称

	while (x < y) {
		if (d < 0) {
			d += 2 * x + 3;
			++x;
		}
		else {
			d += 2 * (x - y) + 5;
			++x;
			--y;
		}

		pDC->SetPixel(y + x0, x + y0, color);//沿45度角对称
		pDC->SetPixel(-y + x0, -x + y0, color);//沿原点对称
		pDC->SetPixel(-y + x0, x + y0, color);//沿y轴对称
		pDC->SetPixel(y + x0, -x + y0, color);//沿x轴对称
		pDC->SetPixel(x + x0, y + y0, color);
		pDC->SetPixel(-x + x0, -y + y0, color);//沿原点对称
		pDC->SetPixel(-x + x0, y + y0, color);//沿y轴对称
		pDC->SetPixel(x + x0, -y + y0, color);//沿x轴对称
	}

}

void C计算机图形学实验一View::BRHCircle(CDC* pDC, int x0, int y0, int r, COLORREF color) {
	int p, x = 0, y = r;
	p = 3 - 2 * r;
	for (; x <= y; ++x) {
		pDC->SetPixel(y + x0, x + y0, color);//沿45度角对称
		pDC->SetPixel(-y + x0, -x + y0, color);//沿原点对称
		pDC->SetPixel(-y + x0, x + y0, color);//沿y轴对称
		pDC->SetPixel(y + x0, -x + y0, color);//沿x轴对称
		pDC->SetPixel(x + x0, y + y0, color);
		pDC->SetPixel(-x + x0, -y + y0, color);//沿原点对称
		pDC->SetPixel(-x + x0, y + y0, color);//沿y轴对称
		pDC->SetPixel(x + x0, -y + y0, color);//沿x轴对称
		if (p >= 0) {
			p += 4 * (x - y) + 10;
			--y;
		}
		else {
			p += 4 * x + 6;
		}
	}
}
// C计算机图形学实验一View 消息处理程序


void C计算机图形学实验一View::OnDrawcircleBrh()
{
	drawingCircle = true;
	CDrawModes.push_back(Mode::BRHC);
}

void C计算机图形学实验一View::OnDrawcircleMidpnt()
{
	drawingCircle = true;
	CDrawModes.push_back(Mode::MidPntC);
}


void C计算机图形学实验一View::OnDrawlineDda()
{
	drawingLine = true;
	drawModes.push_back(Mode::DDA);
}


void C计算机图形学实验一View::OnDrawlineBrh()
{
	drawingLine = true;
	drawModes.push_back(Mode::BRHL);
}


void C计算机图形学实验一View::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (drawingLine) {
		if (firstClick) {
			m_x0s.push_back(point.x);
			m_y0s.push_back(point.y);
			firstClick = false;
			//TODO:赋值
		}
		else {
			//TODO:赋值+算法划线
			m_x1s.push_back(point.x);
			m_y1s.push_back(point.y);
			firstClick = true;
			drawingLine = false;
			Invalidate(true);
		}
	}
	else if (drawingCircle) {
		if (firstClick) {
			m_oxs.push_back(point.x);
			m_oys.push_back(point.y);
			firstClick = false;
			//TODO:赋值圆心
		}
		else {
			//TODO:赋值半径+算法划线
			m_rs.push_back(sqrt(pow(fabs(point.x - m_oxs.back()), 2) + pow(fabs(point.y - m_oys.back()), 2)));
			firstClick = true;
			drawingCircle = false;
			Invalidate(true);
		}
	}
	CView::OnLButtonDown(nFlags, point);
}


void C计算机图形学实验一View::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!firstClick) {
		if (drawingLine || drawingCircle) {
			extrax = point.x;
			extray = point.y;
			Invalidate(true);//刷新
		}
	}
	CView::OnMouseMove(nFlags, point);
}


void C计算机图形学实验一View::OnDrawlineBrhInput()
{
	InputLine iwl;
	iwl.DoModal();

}


void C计算机图形学实验一View::OnBnClickedOk()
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
	m_x0s.push_back(x0);
	m_y0s.push_back(y0);
	m_x1s.push_back(x1);
	m_y1s.push_back(y1);
	drawModes.push_back(Mode::BRHL);
	Invalidate(true);
	DestroyWindow();
}


