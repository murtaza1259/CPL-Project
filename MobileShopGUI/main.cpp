#include <QApplication>
#include "mobileshop.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MobileShop window;
    window.show();

    return app.exec();
}
