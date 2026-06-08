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

    Mat frame;
    namedWindow("Tracking", WINDOW_AUTOSIZE);

    while (cap.read(frame)) {
        imshow("Tracking", frame);

        if (waitKey(1000 / 30) == 27) {
            cout << "Video playback stopped by user." << endl;
            break; 
        }
    }

    cap.release();
    destroyAllWindows();

    return 0;
}