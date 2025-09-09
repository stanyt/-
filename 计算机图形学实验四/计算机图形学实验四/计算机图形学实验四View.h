
// 计算机图形学实验四View.h: C计算机图形学实验四View 类的接口
//

#pragma once
#include"InputW.h"

class C计算机图形学实验四View : public CView
{
protected: // 仅从序列化创建
	C计算机图形学实验四View() noexcept;
	DECLARE_DYNCREATE(C计算机图形学实验四View)

// 特性
public:
	//char DEbug[100];
	struct MyPoint {
		float x, y;
	};
	C计算机图形学实验四Doc* GetDocument() const;
	int nCtrPs,m; 
	MyPoint* pCtrPs = NULL;
	MyPoint*curve=NULL;
	InputW* inputW;
// 操作
public:
	void DDALine(CDC* pDC, int x0, int y0, int x1, int y1, COLORREF color) {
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

	void computeCoefficients(int n, double* c) //n为控制点数目，c为存储空间的首地址，存储内容为系数
	{
		int k, i; double top = 1, sub = 1;
		for (i = 2; i <= n; ++i) /*简化系数求解,求n!*/
		{
			top *= i; sub *= i;
		}
		for (k = 0; k <= n; ++k)  //求 
		{
			c[k] = 1;
			if (k != 0) {
				top /= k;
				sub /= n - k+1;
			}
			c[k] = top / sub;
			//for (i = n; i >= k + 1; i--)       /*求c[k]=n*(n-1)…(k+1) */
			//	c[k] *= i;
			//for (i = n - k; i >= 2; i--)      /*求c[k]/(n-k)!*/
			//	c[k] /= i;
		}
	}
	
	void computePoint(float t, MyPoint* pt, int nCtrPs, MyPoint* pCtrPs, double* c)
	{//pt为所求点，nCtrPs为控制点数目，pCtrPs为存储控制点坐标的空间首地址
		int i, n = nCtrPs - 1;
		double blend, t1 = 1 - t; //基函数的值
		pt->x = 0.0;
		pt->y = 0.0;
		for (i = 0; i <= n; i++)
		{
			blend = c[i] * powl(t, i) * powl(t1, n - i);  /*求 C inti(1-t)n-i */
			pt->x += pCtrPs[i].x * blend;   /*求x(t)*/
			pt->y += pCtrPs[i].y * blend;   /*求y(t)*/
		}
	}
	
	void Bezier(MyPoint* pCtrPs, int nCtrPs, int m, MyPoint* curve)
	{//m个采样点，结果保存在curve所指的数组里面
		int i;
		double* pC = (double*)malloc(nCtrPs * sizeof(double)); //分配系数的存储空间
		computeCoefficients(nCtrPs - 1, pC);
		for (i = 0; i <= m; ++i)
			computePoint(i / (double)m, &curve[i], nCtrPs, pCtrPs, pC);
		free(pC);
	}
	
	void drawPolygon(CDC* pDC, MyPoint* pCtrPs, int nCtrPs)
	{
		for (int i = 0; i < nCtrPs-1; ++i) {
			DDALine(pDC,pCtrPs[i].x,pCtrPs[i].y, pCtrPs[i + 1].x, pCtrPs[i + 1].y,RGB(255,0,0));
		}
	}
	
	void drawBezier(CDC* pDC, MyPoint* curve, int m)
	{
		m = nCtrPs * 30;
		curve = new MyPoint[m + 1]();
		Bezier(pCtrPs, nCtrPs, m, curve);
		for (int i = 0; i < m ; ++i) {
			DDALine(pDC, curve[i].x, curve[i].y, curve[i + 1].x, curve[i + 1].y, RGB(0, 0, 255));
		}
		delete []curve;
	}

	//if (m > 1) {
	//	sprintf_s(DEbug, "起点(%d,%d)\n终点(%d,%d)", curve[0].x, curve[0].y, curve[m].x, curve[m].y);
	//	pDC->TextOutW(100, 200, CString(DEbug));
	//}
	//补齐语句

// 重写
public:
	virtual void OnDraw(CDC* pDC);  // 重写以绘制该视图
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// 实现
public:
	virtual ~C计算机图形学实验四View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnInput();
};

#ifndef _DEBUG  // 计算机图形学实验四View.cpp 中的调试版本
inline C计算机图形学实验四Doc* C计算机图形学实验四View::GetDocument() const
   { return reinterpret_cast<C计算机图形学实验四Doc*>(m_pDocument); }
#endif

