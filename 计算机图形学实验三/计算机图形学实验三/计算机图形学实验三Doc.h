
// 计算机图形学实验三Doc.h: C计算机图形学实验三Doc 类的接口
//


#pragma once


class C计算机图形学实验三Doc : public CDocument
{
protected: // 仅从序列化创建
	C计算机图形学实验三Doc() noexcept;
	DECLARE_DYNCREATE(C计算机图形学实验三Doc)

// 特性
public:
	struct MyObject2D {
		CPoint* Vertexs;
		int Pnts = 0;
		float mid_x = 0;
		float mid_y = 0;
	};
	MyObject2D myobj;
// 操作
public:

// 重写
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// 实现
public:
	virtual ~C计算机图形学实验三Doc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成的消息映射函数
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// 用于为搜索处理程序设置搜索内容的 Helper 函数
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
};
