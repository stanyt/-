
// 计算机图形学实验一View.h: C计算机图形学实验一View 类的接口
//

#pragma once
#include<vector>

class C计算机图形学实验一View : public CView
{
protected: // 仅从序列化创建
	C计算机图形学实验一View() noexcept;
	DECLARE_DYNCREATE(C计算机图形学实验一View)

// 特性
public:
	C计算机图形学实验一Doc* GetDocument() const;
	enum Mode { DDA, BRHL, MidPntC, BRHC };
	void DDALine(CDC* pDC, int x0, int y0, int x1, int y1, COLORREF color);
	void BRHLine(CDC* pDC, int x0, int y0, int x1, int y1, COLORREF color);
	void MidPntCircle(CDC* pDC, int x0, int y0, int r, COLORREF color);
	void BRHCircle(CDC* pDC, int x0, int y0, int r, COLORREF color);
	bool drawingLine, drawingCircle, firstClick;
	std::vector<Mode> drawModes, CDrawModes;
	std::vector<int> m_x0s, m_y0s, m_x1s, m_y1s;
	std::vector<int> m_rs, m_oxs, m_oys;
	int extrax, extray;
	C计算机图形学实验一Doc docdata;
// 操作
public:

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
	virtual ~C计算机图形学实验一View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDrawcircleBrh();
	afx_msg void OnDrawcircleMidpnt();
	afx_msg void OnDrawlineDda();
	afx_msg void OnDrawlineBrh();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnDrawlineBrhInput();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedButton1();
};

#ifndef _DEBUG  // 计算机图形学实验一View.cpp 中的调试版本
inline C计算机图形学实验一Doc* C计算机图形学实验一View::GetDocument() const
   { return reinterpret_cast<C计算机图形学实验一Doc*>(m_pDocument); }
#endif

