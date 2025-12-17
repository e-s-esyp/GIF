#include <Magick++.h>
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <unistd.h>

using namespace std;
using namespace Magick;

void printHelp() {
    cout << "GIF to Sprite Sheet Converter" << endl;
    cout << "Использование: gif_to_sprite [опции] <входной_gif> <выходное_изображение>" << endl;
    cout << "Опции:" << endl;
    cout << "  -c <столбцы>  Количество столбцов в сетке (0 для автоматического расчета)" << endl;
    cout << "  -r <строки>   Количество строк в сетке (0 для автоматического расчета)" << endl;
    cout << "  -n           Отключить нумерацию кадров" << endl;
    cout << "  -b <цвет>    Цвет фона (white, black, transparent, #RRGGBB)" << endl;
    cout << "  -h           Показать эту справку" << endl;
    cout << endl;
    cout << "Примеры:" << endl;
    cout << "  gif_to_sprite -c 4 -n anim.gif output.png" << endl;
    cout << "  gif_to_sprite -b transparent anim.gif sprite.png" << endl;
}

int main(int argc, char** argv) {
    InitializeMagick(*argv);

    int columns = 0;
    int rows = 0;
    bool showNumbers = true;
    string backgroundColor = "white";
    int opt;

    while ((opt = getopt(argc, argv, "c:r:nb:h")) != -1) {
        switch (opt) {
            case 'c':
                columns = stoi(optarg);
                break;
            case 'r':
                rows = stoi(optarg);
                break;
            case 'n':
                showNumbers = false;
                break;
            case 'b':
                backgroundColor = optarg;
                break;
            case 'h':
                printHelp();
                return 0;
            default:
                cerr << "Используйте -h для справки" << endl;
                return 1;
        }
    }

    if (argc - optind < 2) {
        cerr << "Ошибка: укажите входной и выходной файлы" << endl;
        printHelp();
        return 1;
    }

    string inputFile = argv[optind];
    string outputFile = argv[optind + 1];

    try {
        cout << "Обработка: " << inputFile << endl;
        vector<Image> frames;
        readImages(&frames, inputFile);

        if (frames.empty()) {
            cerr << "Ошибка: файл не содержит кадров" << endl;
            return 1;
        }

        size_t frameCount = frames.size();
        size_t frameWidth = frames[0].columns();
        size_t frameHeight = frames[0].rows();

        // Рассчитываем сетку
        if (columns == 0 && rows == 0) {
            columns = ceil(sqrt(frameCount));
        }
        if (rows == 0) {
            rows = ceil((double)frameCount / columns);
        }
        if (columns == 0) {
            columns = ceil((double)frameCount / rows);
        }

        size_t totalWidth = frameWidth * columns;
        size_t totalHeight = frameHeight * rows;

        cout << "Кадров: " << frameCount << endl;
        cout << "Размер кадра: " << frameWidth << "x" << frameHeight << endl;
        cout << "Сетка: " << columns << "x" << rows << endl;
        cout << "Итоговый размер: " << totalWidth << "x" << totalHeight << endl;

        // Создаем результат
        Image result(Geometry(totalWidth, totalHeight), backgroundColor == "transparent" ?
                    Color("none") : Color(backgroundColor));

        if (backgroundColor == "transparent") {
            result.matte(true);
        }

        // Размещаем кадры
        for (size_t i = 0; i < frameCount; ++i) {
            if (i >= columns * rows) break;

            size_t row = i / columns;
            size_t col = i % columns;
            size_t x = col * frameWidth;
            size_t y = row * frameHeight;

            result.composite(frames[i], x, y, OverCompositeOp);

            if (showNumbers) {
                result.fillColor("white");
                result.strokeColor("black");
                result.strokeWidth(1);
                result.annotate(to_string(i + 1),
                               Geometry(30, 30, x + 5, y + 5),
                               NorthWestGravity);
            }
        }

        result.write(outputFile);
        cout << "Сохранено: " << outputFile << endl;

    } catch (Exception &error) {
        cerr << "Ошибка: " << error.what() << endl;
        return 1;
    }

    return 0;
}