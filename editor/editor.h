#ifndef EDITOR_H
#define EDITOR_H

#include <QApplication>
#include <QWidget>

class Editor {

    private:
    QApplication qtApp;
    QWidget ventana;

    public:
    Editor(int argc, char* argv[]);
    Editor(const Editor&) = delete;
    Editor& operator=(const Editor&) = delete;
};

#endif
