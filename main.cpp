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

    double fps = cap.get(CAP_PROP_FPS);

    Point pivot(550, 30); 

    Scalar low_hsv(0, 62, 100);
    Scalar high_hsv(34, 255, 255);

    Mat frame, hsv, mask;
    
    int frame_count = 0;

    namedWindow("Tracking", WINDOW_AUTOSIZE);

    while (cap.read(frame)) {

        cvtColor(frame, hsv, COLOR_BGR2HSV);

        inRange(hsv, low_hsv, high_hsv, mask);

        Moments m = moments(mask, true);
        if (m.m00 > 100) {
            double cX = m.m10 / m.m00;
            double cY = m.m01 / m.m00;
            Point bob_center(cX, cY);

            double dx = cX - pivot.x;
            double dy = cY - pivot.y; 
            double theta = atan2(dx, dy);

            line(frame, pivot, bob_center, Scalar(255, 0, 0), 2);
            circle(frame, bob_center, 5, Scalar(0, 255, 0), -1);
            
            string txt = "Angle: " + to_string(theta * 180.0 / CV_PI) + " deg";
            putText(frame, txt, Point(20, 40), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255, 255, 255), 2);
        }

        imshow("Tracking", frame);
        frame_count++;

        if (waitKey(1000 / fps) == 27) break; 
    }

    cap.release();
    destroyAllWindows();

    return 0;
}