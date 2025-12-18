#include <opencv2/opencv.hpp>
#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include <Windows.h>
#include <iostream>

using namespace std;
using namespace cv;

Mat screencap()
{
    HWND hwndDesktop = GetDesktopWindow();
    HDC hwindowDC = GetDC(hwndDesktop);
    HDC memoryDeviceContext = CreateCompatibleDC(hwindowDC);

    RECT windowRect;

    GetClientRect(hwndDesktop, & windowRect);
    auto height = windowRect.bottom;
    auto width = windowRect.right;
    HBITMAP bitmap = CreateCompatibleBitmap(hwindowDC, width, height);

    SelectObject(memoryDeviceContext, bitmap);

    BitBlt(memoryDeviceContext, 0, 0, width, height, hwindowDC, 0, 0, SRCCOPY);

    BITMAPINFOHEADER bi;
    bi.biSize = sizeof(BITMAPINFOHEADER);
    bi.biWidth = width;
    bi.biHeight = -height;
    bi.biPlanes = 1;
    bi.biBitCount = 32;
    bi.biCompression = BI_RGB;
    bi.biSizeImage = 0;
    bi.biXPelsPerMeter = 0;
    bi.biYPelsPerMeter = 0;
    bi.biClrUsed = 0;
    bi.biClrImportant = 0;

    Mat mat = Mat(height, width, CV_8UC4);

    GetDIBits(memoryDeviceContext, bitmap, 0, height, mat.data, (BITMAPINFO*)&bi, DIB_RGB_COLORS);

    DeleteObject(bitmap);
    DeleteDC(memoryDeviceContext);
    ReleaseDC(hwndDesktop, hwindowDC);

    return mat;

}

void leftClick() {

    INPUT inputs[2] = {};
    inputs[0].type = INPUT_MOUSE;
    inputs[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

    inputs[1].type = INPUT_MOUSE;
    inputs[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;

    SendInput(2, inputs, sizeof(INPUT));
}

int main()
{

    while(true)
    {
        cv::Mat mask;

        Mat target = screencap();

        //Mat out of a part of the screen
        Mat cropped_mat = target(Rect(250,250,100,100));
        Mat cropped_matHSV;

        //Detect if cropped part is green
        cvtColor(cropped_mat, cropped_matHSV, COLOR_BGR2HSV);
        cv::inRange(cropped_matHSV, Scalar(40, 40,40), Scalar(70, 255,255) , mask);
        auto count = cv::countNonZero(mask);

        if(count > 0)
        {
            leftClick();
        }

        cv::waitKey(1);
    }
    
    return 0;
}
