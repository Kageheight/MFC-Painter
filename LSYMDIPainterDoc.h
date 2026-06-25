
// LSYMDIPainterDoc.h: CLSYMDIPainterDoc 클래스의 인터페이스
//


#pragma once

#include <vector>
#include "PointF64.h"
#include "LSYMDIPainterDoc.h"

class CLSYMDIPainterView;

class CLSYMDIPainterDoc : public CDocument
{
protected: // serialization에서만 만들어집니다.
	CLSYMDIPainterDoc() noexcept;
	DECLARE_DYNCREATE(CLSYMDIPainterDoc)

// 특성입니다.
public:

// 작업입니다.
public:

// 재정의입니다.
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// 구현입니다.
public:
	virtual ~CLSYMDIPainterDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 생성된 메시지 맵 함수
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// 검색 처리기에 대한 검색 콘텐츠를 설정하는 도우미 함수
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS

private:
	bool SerializeData(FILE* pFileSave);
	bool DeserializeData(FILE* pFileSave);
	bool InitCRC32Table();
	bool CalculateCRC32(const uint8_t* pU8Buffer, size_t stData, uint32_t& u32CRCRes);

public:
	bool SaveFile(CString strFileName);
	bool LoadFile(CString strFileName);
	bool GetView(CLSYMDIPainterView** pViewFind);

private:
	struct SPointData
	{
		double f64X;
		double f64Y;
		int32_t i32Thickness;
		int32_t i32Color;
	};

private:
	int8_t m_arrI8Header[11];
	uint32_t m_u32VertexSize;
	uint32_t m_u32VertexGroupCount;
	uint32_t* m_pU32VertexCount;
	SPointData** m_ppPtdVertex;
	uint32_t m_u32CRC32;
	std::vector<std::vector<CPointF64>>& m_vct2F64Point;
	uint32_t m_arrU32CRCTable[256];
	int8_t m_arrI8HeaderTemp[11];
};
