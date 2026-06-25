
// LSYMDIPainterDoc.cpp: CLSYMDIPainterDoc 클래스의 구현
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS는 미리 보기, 축소판 그림 및 검색 필터 처리기를 구현하는 ATL 프로젝트에서 정의할 수 있으며
// 해당 프로젝트와 문서 코드를 공유하도록 해 줍니다.
#ifndef SHARED_HANDLERS
#include "LSYMDIPainter.h"
#endif

#include <propkey.h>
#include "LSYMDIPainterDoc.h"
#include "LSYMDIPainterView.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CLSYMDIPainterDoc

IMPLEMENT_DYNCREATE(CLSYMDIPainterDoc, CDocument)

BEGIN_MESSAGE_MAP(CLSYMDIPainterDoc, CDocument)
END_MESSAGE_MAP()


// CLSYMDIPainterDoc 생성/소멸

CLSYMDIPainterDoc::CLSYMDIPainterDoc() noexcept:
	m_u32VertexSize(sizeof(SPointData)),
	m_u32VertexGroupCount(0),
	m_pU32VertexCount(nullptr),
	m_ppPtdVertex(nullptr),
	m_u32CRC32(0),
	m_vct2F64Point(*new std::vector<std::vector<CPointF64>>),
	m_arrU32CRCTable{}
{
	int8_t arrI8Temp[11] = { 'F','o','u','r','t','h','L','o','g','i','c' };

	for(uint32_t u32I = 0; u32I < 11; u32I++)
		m_arrI8HeaderTemp[u32I] = arrI8Temp[u32I];

	for(uint32_t u32I = 0; u32I < 11; u32I++)
		m_arrI8Header[u32I] = arrI8Temp[u32I];
}

CLSYMDIPainterDoc::~CLSYMDIPainterDoc()
{
	delete& m_vct2F64Point;
}

BOOL CLSYMDIPainterDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 재초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	SetTitle(::AfxGetAppName());

	return TRUE;
}




// CLSYMDIPainterDoc serialization

void CLSYMDIPainterDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 여기에 저장 코드를 추가합니다.
	}
	else
	{
		// TODO: 여기에 로딩 코드를 추가합니다.
	}
}

#ifdef SHARED_HANDLERS

// 축소판 그림을 지원합니다.
void CLSYMDIPainterDoc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	// 문서의 데이터를 그리려면 이 코드를 수정하십시오.
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	CString strText = _T("TODO: implement thumbnail drawing here");
	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}

// 검색 처리기를 지원합니다.
void CLSYMDIPainterDoc::InitializeSearchContent()
{
	CString strSearchContent;
	// 문서의 데이터에서 검색 콘텐츠를 설정합니다.
	// 콘텐츠 부분은 ";"로 구분되어야 합니다.

	// 예: strSearchContent = _T("point;rectangle;circle;ole object;");
	SetSearchContent(strSearchContent);
}

void CLSYMDIPainterDoc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = nullptr;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != nullptr)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif // SHARED_HANDLERS

// CLSYMDIPainterDoc 진단 

#ifdef _DEBUG
void CLSYMDIPainterDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CLSYMDIPainterDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CLSYMDIPainterDoc 명령

bool CLSYMDIPainterDoc::SerializeData(FILE* pFileSave)
{
	bool bReturn = false;
	std::vector<std::vector<CPointF64>> vct2F64Raw{};
	CLSYMDIPainterView* pViewDoc = nullptr;
	bool bSaveSuccess = true;
	const uint32_t u32HeaderLength = 11;

	do
	{
		if(!pFileSave)
			break;

		if(GetView(&pViewDoc) == false)
			break;

		pViewDoc->GetPointData(vct2F64Raw);

		m_u32VertexGroupCount = (uint32_t)vct2F64Raw.size();

		if(m_u32VertexGroupCount > 0)
		{
			m_pU32VertexCount = (uint32_t*)malloc(sizeof(uint32_t) * m_u32VertexGroupCount);
			m_ppPtdVertex = new SPointData * [m_u32VertexGroupCount];

			if(!m_pU32VertexCount || !m_ppPtdVertex)
				break;

			for(uint32_t u32I = 0; u32I < m_u32VertexGroupCount; u32I++)
			{
				m_pU32VertexCount[u32I] = (uint32_t)vct2F64Raw[u32I].size();
				m_ppPtdVertex[u32I] = new SPointData[m_u32VertexSize * m_pU32VertexCount[u32I]];

				if(!m_ppPtdVertex[u32I])
				{
					u32I = m_u32VertexGroupCount;
					bSaveSuccess = false;

					break;
				}
			}

			if(bSaveSuccess == false)
				break;

			for(uint32_t u32I = 0; u32I < m_u32VertexGroupCount; u32I++)
			{
				for(uint32_t u32J = 0; u32J < m_pU32VertexCount[u32I]; u32J++)
				{
					m_ppPtdVertex[u32I][u32J].f64X = vct2F64Raw[u32I][u32J].m_f64X;
					m_ppPtdVertex[u32I][u32J].f64Y = vct2F64Raw[u32I][u32J].m_f64Y;
					m_ppPtdVertex[u32I][u32J].i32Thickness = vct2F64Raw[u32I][u32J].m_i32LineThickness;
					m_ppPtdVertex[u32I][u32J].i32Color = vct2F64Raw[u32I][u32J].m_sLineColor;
				}
			}
		}

		fwrite(m_arrI8Header, sizeof(int8_t) * u32HeaderLength, 1, pFileSave);
		fwrite(&m_u32VertexSize, sizeof(uint32_t), 1, pFileSave);
		fwrite(&m_u32VertexGroupCount, sizeof(uint32_t), 1, pFileSave);

		for(uint32_t u32I = 0; u32I < m_u32VertexGroupCount; u32I++)
		{
			fwrite(&m_pU32VertexCount[u32I], sizeof(uint32_t), 1, pFileSave);

			for(uint32_t u32J = 0; u32J < m_pU32VertexCount[u32I]; u32J++)
				fwrite(&m_ppPtdVertex[u32I][u32J], m_u32VertexSize, 1, pFileSave);
		}

		bReturn = true;
	}
	while(false);

	if(m_pU32VertexCount)
	{
		free(m_pU32VertexCount);

		m_pU32VertexCount = nullptr;
	}

	for(uint32_t u32I = 0; u32I < m_u32VertexGroupCount; u32I++)
	{
		if(m_ppPtdVertex[u32I])
		{
			delete[] m_ppPtdVertex[u32I];

			m_ppPtdVertex[u32I] = nullptr;
		}
	}

	if(m_ppPtdVertex)
	{
		delete[] m_ppPtdVertex;

		m_ppPtdVertex = nullptr;
	}

	return bReturn;
}

bool CLSYMDIPainterDoc::DeserializeData(FILE* pFileLoad)
{
	bool bReturn = false;
	CPointF64 ptdInput;
	size_t stByteMax, stByteSum;
	bool bLoadSuccess = true;
	const uint32_t u32HeaderLength = 11;
	uint32_t u32SavedCRC, u32Temp;

	do
	{
		if(!pFileLoad)
			break;

		u32Temp = 0;
		stByteSum = 0;
		m_u32VertexGroupCount = 0;

		for(uint32_t u32I = 0; u32I < m_vct2F64Point.size(); u32I++)
			m_vct2F64Point[u32I].clear();

		m_vct2F64Point.clear();

		if(fseek(pFileLoad, 0, SEEK_END) != 0)
			break;

		stByteMax = ftell(pFileLoad);

		if(stByteMax == NULL)
			break;

		if(fseek(pFileLoad, 0, SEEK_SET) != 0)
			break;

		if(stByteMax < size_t(sizeof(int8_t) * u32HeaderLength + sizeof(uint32_t) * 3)) // check file size
			break;

		if((stByteMax - size_t(sizeof(int8_t) * u32HeaderLength + sizeof(uint32_t) * 3)) % 4 != 0)
			break;

		fread(m_arrI8Header, sizeof(int8_t) * u32HeaderLength, 1, pFileLoad);

		if(ferror(pFileLoad) || !m_arrI8Header)
			break;

		for(uint32_t u32I = 0; u32I < u32HeaderLength; u32I++) // read header
		{
			if(m_arrI8Header[u32I] != m_arrI8HeaderTemp[u32I])
			{
				bLoadSuccess = false;

				break;
			}

			stByteSum += sizeof(int8_t);
		}

		if(bLoadSuccess == false)
			break;

		fread(&m_u32VertexSize, sizeof(uint32_t), 1, pFileLoad); // read point size

		if(ferror(pFileLoad))
			break;

		if(m_u32VertexSize != sizeof(SPointData))
			break;

		stByteSum += sizeof(uint32_t);

		fread(&m_u32VertexGroupCount, sizeof(uint32_t), 1, pFileLoad); // read group count

		if(ferror(pFileLoad))
			break;

		uint64_t u64VertexCountSum = (uint64_t)m_u32VertexGroupCount * sizeof(uint32_t);

		if(u64VertexCountSum > stByteMax - size_t(sizeof(int8_t) * u32HeaderLength + sizeof(uint32_t) * 3))
			break;

		stByteSum += sizeof(uint32_t);

		if(m_u32VertexGroupCount > 0)
		{
			u32Temp = m_u32VertexGroupCount;
			m_pU32VertexCount = (uint32_t*)malloc(sizeof(uint32_t) * m_u32VertexGroupCount);
			m_ppPtdVertex = new SPointData * [m_u32VertexGroupCount];

			if(!m_pU32VertexCount || !m_ppPtdVertex)
				break;

			for(uint32_t u32I = 0; u32I < m_u32VertexGroupCount; u32I++)
			{
				fread(&m_pU32VertexCount[u32I], sizeof(uint32_t), 1, pFileLoad);

				if(ferror(pFileLoad))
				{
					bLoadSuccess = false;
					break;
				}

				stByteSum += sizeof(uint32_t);
				stByteSum += sizeof(SPointData) * m_pU32VertexCount[u32I];

				if(stByteSum > stByteMax - sizeof(uint32_t))
				{
					u32I = m_u32VertexGroupCount;
					u32Temp = u32I;
					bLoadSuccess = false;

					break;
				}

				if(m_pU32VertexCount[u32I] == 0)
					continue;

				m_ppPtdVertex[u32I] = new SPointData[m_u32VertexSize * m_pU32VertexCount[u32I]];

				if(!m_ppPtdVertex[u32I])
				{
					u32I = m_u32VertexGroupCount;
					bLoadSuccess = false;

					break;
				}

				for(uint32_t u32J = 0; u32J < m_pU32VertexCount[u32I]; u32J++)
				{
					fread(&m_ppPtdVertex[u32I][u32J], m_u32VertexSize, 1, pFileLoad);

					if(ferror(pFileLoad))
					{
						bLoadSuccess = false;
						break;
					}
				}

				if(bLoadSuccess == false)
					break;
			}

			if(bLoadSuccess == false)
				break;

			m_vct2F64Point.resize(m_u32VertexGroupCount);

			for(uint32_t u32I = 0; u32I < m_u32VertexGroupCount; u32I++)
			{
				for(uint32_t u32J = 0; u32J < m_pU32VertexCount[u32I]; u32J++)
				{
					ptdInput.m_f64X = m_ppPtdVertex[u32I][u32J].f64X;
					ptdInput.m_f64Y = m_ppPtdVertex[u32I][u32J].f64Y;
					ptdInput.m_i32LineThickness = m_ppPtdVertex[u32I][u32J].i32Thickness;
					ptdInput.m_sLineColor = m_ppPtdVertex[u32I][u32J].i32Color;

					m_vct2F64Point[u32I].push_back(ptdInput);
				}
			}
		}

		fread(&u32SavedCRC, sizeof(uint32_t), 1, pFileLoad);

		if(ferror(pFileLoad))
			break;

		if(u32SavedCRC != m_u32CRC32)
			break;

		bReturn = true;
	}
	while(false);

	for(uint32_t u32I = 0; u32I < u32Temp; u32I++)
	{
		if(m_pU32VertexCount[u32I] == 0)
			continue;

		if(m_ppPtdVertex[u32I])
		{
			delete[] m_ppPtdVertex[u32I];

			m_ppPtdVertex[u32I] = nullptr;
		}
	}

	if(m_ppPtdVertex)
	{
		delete[] m_ppPtdVertex;

		m_ppPtdVertex = nullptr;
	}

	if(m_pU32VertexCount)
	{
		free(m_pU32VertexCount);

		m_pU32VertexCount = nullptr;
	}

	return bReturn;
}

bool CLSYMDIPainterDoc::InitCRC32Table()
{
	bool bReturn = false;
	uint32_t u32CRC;

	do
	{
		for(uint32_t u32I = 0; u32I < 256; u32I++)
		{
			u32CRC = u32I;

			for(uint32_t u32J = 0; u32J < 8; u32J++)
				u32CRC = (u32CRC & 1) ? (u32CRC >> 1) ^ 0xEDB88320 : (u32CRC >> 1);

			m_arrU32CRCTable[u32I] = u32CRC;
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterDoc::CalculateCRC32(const uint8_t* pU8Buffer, size_t stData, uint32_t& u32CRCRes)
{
	bool bReturn = false;

	do
	{
		if(!pU8Buffer)
			break;

		for(size_t stI = 0; stI < stData; stI++)
			u32CRCRes = (u32CRCRes >> 8) ^ m_arrU32CRCTable[(u32CRCRes ^ pU8Buffer[stI]) & 0xFF];

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterDoc::LoadFile(CString strFilePath)
{
	bool bReturn = false;
	FILE* pFileLoad = nullptr;
	const uint32_t u32BufferMax = 4096;
	uint8_t arrU8Buffer[u32BufferMax];
	size_t stByteRead, stByteMax, stByteSum;
	bool bLoadSuccess = true;
	const wchar_t* pWcFilePath = nullptr;
	
	do
	{
		pWcFilePath = (const wchar_t*)strFilePath;
		
		if(_wfopen_s(&pFileLoad, pWcFilePath, L"rb") != 0) // get CRC
			break;

		InitCRC32Table();

		if(fseek(pFileLoad, 0, SEEK_END) != 0)
			break;

		stByteMax = ftell(pFileLoad) - sizeof(uint32_t);

		if(stByteMax == NULL)
			break;

		if(fseek(pFileLoad, 0, SEEK_SET) != 0)
			break;

		m_u32CRC32 = 0xFFFFFFFF;
		stByteSum = 0;

		while(stByteRead = fread(arrU8Buffer, 1, sizeof(arrU8Buffer), pFileLoad))
		{
			if(ferror(pFileLoad))
			{
				bLoadSuccess = false;
				break;
			}

			stByteSum += stByteRead;

			if(stByteSum >= stByteMax)
			{
				stByteRead -= (stByteSum - stByteMax);

				CalculateCRC32(arrU8Buffer, stByteRead, m_u32CRC32);

				break;
			}

			CalculateCRC32(arrU8Buffer, stByteRead, m_u32CRC32);
		}

		if(bLoadSuccess == false)
			break;

		m_u32CRC32 ^= 0xFFFFFFFF;

		if(fclose(pFileLoad) != 0)
			break;

		if(_wfopen_s(&pFileLoad, pWcFilePath, L"rb") != 0) // load data
			break;

		if(DeserializeData(pFileLoad) == false)
		{
			fclose(pFileLoad);

			break;
		}

		if(fclose(pFileLoad) != 0)
			break;

		CLSYMDIPainterView* pViewDoc = nullptr;

		if(GetView(&pViewDoc) == false)
			break;

		pViewDoc->SetPointData(m_vct2F64Point);

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterDoc::GetView(CLSYMDIPainterView** pViewFind)
{
	bool bReturn = false;
	
	do
	{
		POSITION posTemp = GetFirstViewPosition();
		CView* pViewTemp = nullptr;

		while(posTemp != NULL)
		{
			pViewTemp = GetNextView(posTemp);

			if(!pViewTemp)
				break;

			if(pViewTemp->IsKindOf(RUNTIME_CLASS(CLSYMDIPainterView)))
			{
				*pViewFind = (CLSYMDIPainterView*)pViewTemp;
				break;
			}
		}

		if(!(*pViewFind))
			break;

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CLSYMDIPainterDoc::SaveFile(CString strFilePath)
{
	bool bReturn = false;
	FILE* pFileSave = nullptr;
	uint8_t arrU8Buffer[4096];
	uint32_t u32TotalCRC;
	size_t stByteRead;
	bool bSaveSuccess = true;
	const wchar_t* pWcFilePath = nullptr;

	do
	{
		pWcFilePath = (const wchar_t*)strFilePath;

		if(_wfopen_s(&pFileSave, pWcFilePath, L"wb") != 0)
			break;

		if(SerializeData(pFileSave) == false)
		{
			fclose(pFileSave);

			break;
		}

		if(fclose(pFileSave) != 0)
			break;

		if(_wfopen_s(&pFileSave, pWcFilePath, L"rb") != 0) // get CRC32
			break;

		InitCRC32Table();

		u32TotalCRC = 0xFFFFFFFF;

		while(stByteRead = fread(arrU8Buffer, 1, sizeof(arrU8Buffer), pFileSave))
		{
			if(stByteRead == EOF)
			{
				bSaveSuccess = false;

				break;
			}

			CalculateCRC32(arrU8Buffer, stByteRead, u32TotalCRC);
		}

		if(bSaveSuccess == false)
			break;

		u32TotalCRC ^= 0xFFFFFFFF;

		if(fclose(pFileSave) != 0)
			break;

		if(_wfopen_s(&pFileSave, pWcFilePath, L"a+b") != 0) // write CRC32
			break;

		fwrite(&u32TotalCRC, sizeof(uint32_t), 1, pFileSave);

		if(fclose(pFileSave) != 0)
			break;

		bReturn = true;
	}
	while(false);

	return bReturn;
}
