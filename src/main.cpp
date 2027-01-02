#include "ui/share_screen.h"
#include <QtWidgets/QApplication>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QIcon>
#include <QMessageBox>


#include "screen/screen_manager.h"
#include <QDebug>
#include "app_controller.h"

#include <Processing.NDI.Lib.h>

struct NdiRuntime {
    NdiRuntime() { NDIlib_initialize(); }
    ~NdiRuntime() { NDIlib_destroy(); }
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);



    NdiRuntime ndi;

    AppController controller;
    controller.run();

    return app.exec();
}