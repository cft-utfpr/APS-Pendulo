#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
using namespace cv;

int main(int argc, char const *argv[])
{
    VideoCapture cap("pendulo.mp4");

    if(!cap.isOpened()){
        cout << "Error opening video stream or file" << endl;
        return -1;
    }

    Scalar low_hsv(0, 62, 100);
    Scalar high_hsv(34, 255, 255);

    Mat frame, hsv, mask;
    

    namedWindow("Tracking", WINDOW_AUTOSIZE);

    while (cap.read(frame)) {

        cvtColor(frame, hsv, COLOR_BGR2HSV);

        inRange(hsv, low_hsv, high_hsv, mask);

        imshow("Tracking", mask);

        if (waitKey(1000 / 30) == 27) break; 
    }

    cap.release();
    destroyAllWindows();
    
    return 0;
}