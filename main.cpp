#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;
using namespace cv;

int main()
{
    VideoCapture cap("pendulo.mp4");
    if (!cap.isOpened()) {
        cout << "Erro: nao foi possivel abrir o video." << endl;
        return -1;
    }

    double mass = 0.1; // kg
    double radius = 0.5; // m (comprimento do fio)
    double fps = cap.get(CAP_PROP_FPS);

    Point pivot(550, 30); // posição do pivô em pixels - ajuste conforme seu vídeo

    // faixa de cor HSV do bob - ajuste conforme a cor do seu pêndulo
    Scalar low_hsv(0,  62, 100);
    Scalar max_hsv(34, 255, 255);

    vector<double> time_history;
    vector<double> pos_history;

    Mat frame, hsv, mask;
    int frame_count = 0;
    double last_velocity = 0;

    namedWindow("Tracking", WINDOW_AUTOSIZE);

    while (cap.read(frame)) {
        // detecta o bob pela cor
        cvtColor(frame, hsv, COLOR_BGR2HSV);
        inRange(hsv, low_hsv, max_hsv, mask);

        // calcula o centro da região colorida detectada
        Moments m = moments(mask, true);
        if (m.m00 > 100) {
            double cX = m.m10 / m.m00;
            double cY = m.m01 / m.m00;
            Point bob(cX, cY);

            double dx    = cX - pivot.x;
            double dy    = cY - pivot.y;
            double theta = atan2(dx, dy); // ângulo em relação à vertical

            double current_time = frame_count / fps;
            time_history.push_back(current_time);
            pos_history.push_back(cX);

            line(frame, pivot, bob, Scalar(255, 0, 0), 2);
            circle(frame, bob, 8, Scalar(0, 255, 0), -1);

            if (pos_history.size() > 1) {
                double dx_pos = pos_history.back() - pos_history[pos_history.size() - 2];
                double dt     = time_history.back() - time_history[time_history.size() - 2];

                double pixel_size = radius / norm(Point2d(dx, dy));
                double velocity = (dt != 0) ? (dx_pos / dt) : 0;

                // mudança de sinal na velocidade = inversão de direção
                if (velocity * last_velocity < 0)
                    cout << "Inversao em t=" << current_time << "s" << endl;

                if (velocity != 0)
                    last_velocity = velocity;

                string txt = "Vel: " + to_string(velocity * pixel_size) + " m/s";
                putText(frame, txt, Point(20, 40), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255,255,255), 2);
            }

            string txt = "Angulo: " + to_string(theta * 180.0 / CV_PI) + " graus";
            putText(frame, txt, Point(20, 75), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255,255,255), 2);
        }

        imshow("Tracking", frame);
        frame_count++;
        if (waitKey((int)(1000 / fps)) == 27) break; // ESC para sair
    }

    cap.release();
    destroyAllWindows();

    if (pos_history.size() < 2) {
        cout << "Erro: dados insuficientes." << endl;
        return -1;
    }

    // --- Cálculo dos parâmetros ---

    // equilíbrio = média entre o X máximo e mínimo registrados
    auto [it_min, it_max] = minmax_element(pos_history.begin(), pos_history.end());
    double Bx = (*it_max + *it_min) / 2.0;

    // encontra os picos: pontos onde a amplitude é maior que os vizinhos
    vector<double> peak_times;
    vector<double> peak_amplitudes;

    for (size_t i = 1; i < pos_history.size() - 1; i++) {
        double prev = abs(pos_history[i-1] - Bx);
        double curr = abs(pos_history[i]   - Bx);
        double next = abs(pos_history[i+1] - Bx);

        if (curr > prev && curr > next && curr > 10.0) {
            peak_times.push_back(time_history[i]);
            peak_amplitudes.push_back(curr);
        }
    }

    if (peak_times.size() < 2) {
        cout << "Erro: poucos picos encontrados. Verifique o rastreamento." << endl;
        return -1;
    }

    // A = amplitude do primeiro pico
    double A = peak_amplitudes[0];

    // phi = 0 porque a equação começa sincronizada no primeiro pico
    double phi = 0.0;

    // período = tempo médio entre picos consecutivos × 2 (cada intervalo é meio ciclo)
    double total_time  = peak_times.back() - peak_times[0];
    double half_cycles = peak_times.size() - 1;
    double period = (total_time / half_cycles) * 2.0;
    double omega  = (2.0 * CV_PI) / period;

    // gamma e b pelo decaimento entre o primeiro e o último pico
    double delta_t = peak_times.back() - peak_times[0];
    double gamma   = log(peak_amplitudes.front() / peak_amplitudes.back()) / delta_t;
    double b       = 2.0 * mass * gamma;

    cout << "\n=======================================================" << endl;
    cout << "         PARAMETROS DO PENDULO AMORTECIDO             " << endl;
    cout << "=======================================================" << endl;
    cout << "  Equacao: x(t) = A * e^(-gamma*t) * cos(omega*t + phi) + Bx" << endl;
    cout << "-------------------------------------------------------" << endl;
    cout << "  A     (Amplitude inicial)    = " << A     << " pixels" << endl;
    cout << "  omega (Frequencia angular)   = " << omega << " rad/s"  << endl;
    cout << "  phi   (Fase inicial)         = " << phi   << " rad"    << endl;
    cout << "  b     (Const. amortecimento) = " << b     << " kg/s"   << endl;
    cout << "-------------------------------------------------------" << endl;
    cout << "  Bx    (Posicao de equilibrio)= " << Bx                   << " pixels" << endl;
    cout << "  T     (Periodo)              = " << period                << " s"      << endl;
    cout << "  g     (Gravidade estimada)   = " << radius * omega * omega << " m/s^2" << endl;
    cout << "=======================================================" << endl;

    return 0;
}