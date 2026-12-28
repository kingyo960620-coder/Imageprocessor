#include <QApplication>
#include "imageprocessor.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ImageProcessor window;
    window.show();
    return app.exec();
}
