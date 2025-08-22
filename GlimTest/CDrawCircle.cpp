#include "pch.h"
#include "CDrawCircle.h"
#include <random>

IMPLEMENT_DYNAMIC(CDrawCircle, CDialogEx)

CDrawCircle::CDrawCircle(CWnd* pParent)
    : CDialogEx(IDD_DIALOG1, pParent), m_selectedIndex(-1), m_dragging(false), m_radius(20.0), m_thickness(2), m_running(false)
{
}

CDrawCircle::~CDrawCircle()
{
}

void CDrawCircle::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDrawCircle, CDialogEx)
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE()
    ON_BN_CLICKED(IDC_BUTTON_INIT, &CDrawCircle::OnBnClickedButtonInit)
    ON_BN_CLICKED(IDC_BUTTON_RANDOMMOVE, &CDrawCircle::OnBnClickedButtonRandomMove)
END_MESSAGE_MAP()

BOOL CDrawCircle::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    return TRUE;
}

void CDrawCircle::OnPaint()
{
    CPaintDC dc(this);

    CRect rect;
    GetClientRect(&rect);
    int width = rect.Width();
    int height = rect.Height();

    CImage image;
    HRESULT hr = image.Create(width, height, 32); // 32비트 ARGB
    if (FAILED(hr)) return;
        
    int pitch = image.GetPitch();
    BYTE* pBits = (BYTE*)image.GetBits();
    if (!pBits) return;

    for (int y = 0; y < height; y++)
    {
        DWORD* row = (DWORD*)(pBits + y * pitch);  // pitch를 사용해서 안전하게 접근
        for (int x = 0; x < width; x++)
        {
            row[x] = 0xFFFFFFFF; // 흰색
        }
    }

    DWORD* fm = nullptr;
    if (pitch > 0)
        fm = (DWORD*)pBits;
    else
        fm = (DWORD*)(pBits + (height - 1) * (-pitch));

    for (auto& p : m_clickPoints)
    {
        DrawCircle(&image, p, (int)m_radius, 0xFF0000FF); // 파랑
        DrawCross(&image, p);
    }

    if (m_clickPoints.size() == 3)
    {
        PointF center;
        double radius;
        if (CalcCircumcircle(m_clickPoints[0], m_clickPoints[1], m_clickPoints[2], center, radius))
        {
            DrawCircle(&image, center, (int)radius, 0xFF00FF00); // 녹색
        }
    }

    image.Draw(dc.m_hDC, 0, 0);
}

void CDrawCircle::SetPixelCImage(CImage* image, int x, int y, DWORD color)
{
    if (!image) return;

    int width = image->GetWidth();
    int height = image->GetHeight();
    int pitch = image->GetPitch();
    BYTE* pBits = (BYTE*)image->GetBits();

    if (x < 0 || x >= width || y < 0 || y >= height) return;

    DWORD* pLine = (DWORD*)(pBits + y * pitch);
    pLine[x] = color;
}

void CDrawCircle::DrawCircle(CImage* image, PointF p, int r, DWORD color)
{
    int width = image->GetWidth();
    int height = image->GetHeight();

    for (int y = -r; y <= r; y++)
    {
        for (int x = -r; x <= r; x++)
        {
            int dx = x;
            int dy = y;
            if (dx * dx + dy * dy >= (r - m_thickness) * (r - m_thickness) &&
                dx * dx + dy * dy <= (r + m_thickness) * (r + m_thickness))
            {
                SetPixelCImage(image, (int)p.x + x, (int)p.y + y, color);
            }
        }
    }
}

bool CDrawCircle::IsInCircle(int i, int j, PointF p, int radius)
{
    bool bRet = false;

    double dx = i - p.x;
    double dy = j - p.y;
	double dDist = dx * dx + dy * dy;

    if( dDist <= radius * radius)
    {
        bRet = true;
	}

    return bRet;
}

bool CDrawCircle::CalcCircumcircle(PointF p1, PointF p2, PointF p3, PointF& center, double& radius)
{
    double d = 2 * (p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) + p3.x * (p1.y - p2.y));
    if (fabs(d) < 1e-6) return false;

    double ux = ((p1.x * p1.x + p1.y * p1.y) * (p2.y - p3.y) +
        (p2.x * p2.x + p2.y * p2.y) * (p3.y - p1.y) +
        (p3.x * p3.x + p3.y * p3.y) * (p1.y - p2.y)) / d;
    double uy = ((p1.x * p1.x + p1.y * p1.y) * (p3.x - p2.x) +
        (p2.x * p2.x + p2.y * p2.y) * (p1.x - p3.x) +
        (p3.x * p3.x + p3.y * p3.y) * (p2.x - p1.x)) / d;

    center = { ux, uy };
    radius = sqrt((p1.x - ux) * (p1.x - ux) + (p1.y - uy) * (p1.y - uy));
    return true;
}

void CDrawCircle::DrawCross(CImage* pImage, PointF p)
{
    int size = 5;
    for (int i = -size; i <= size; i++)
    {
        SetPixelCImage(pImage, (int)p.x + i, (int)p.y, 0xFFFF0000); // 가로
        SetPixelCImage(pImage, (int)p.x, (int)p.y + i, 0xFFFF0000); // 세로
    }
}

void CDrawCircle::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (m_clickPoints.size() < 3)
    {
        m_clickPoints.push_back({ (double)point.x, (double)point.y });
    }
    else
    {
        for (int i = 0; i < 3; i++)
        {
            double dx = point.x - m_clickPoints[i].x;
            double dy = point.y - m_clickPoints[i].y;
            if (dx * dx + dy * dy <= m_radius * m_radius)
            {
                m_selectedIndex = i;
                m_dragging = true;
                break;
            }
        }
        //if (!m_dragging)
        //{
        //    m_clickPoints.erase(m_clickPoints.begin());  // 첫 번째 삭제
        //    m_clickPoints.push_back({ (double)point.x, (double)point.y }); // 새 좌표 추가
        //}
    }
    Invalidate();
    CDialogEx::OnLButtonDown(nFlags, point);
}

void CDrawCircle::OnLButtonUp(UINT nFlags, CPoint point)
{
    m_dragging = false;
    m_selectedIndex = -1;
    CDialogEx::OnLButtonUp(nFlags, point);
}

void CDrawCircle::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_dragging && m_selectedIndex != -1)
    {
        m_clickPoints[m_selectedIndex] = { (double)point.x, (double)point.y };
        Invalidate();
    }
    CDialogEx::OnMouseMove(nFlags, point);
}

void CDrawCircle::OnBnClickedButtonInit()
{
    if (m_running)
    {
        m_stopRequested = true;
    }

    m_clickPoints.clear();
    Invalidate();
}

void CDrawCircle::OnBnClickedButtonRandomMove()
{
    if (m_clickPoints.size() < 3) return;
    if (m_running) return;

    m_running = true;
    m_stopRequested = false;
    StartRandomMoveThread();
}

void CDrawCircle::StartRandomMoveThread()
{
    std::thread([this]() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> disX(50, 400);
        std::uniform_int_distribution<> disY(50, 400);

        for (int i = 0; i < 10 && !m_stopRequested; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                m_clickPoints[j] = { (double)disX(gen), (double)disY(gen) };
            }
            Invalidate();
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        m_running = false;
        }).detach();
}
