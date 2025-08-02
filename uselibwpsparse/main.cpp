#include "mainwindow.h"

#include <QApplication>

#include <libwps/libwps.h>
#include <iostream>
#include <librevenge-generators/RVNGTextDrawingGenerator.h>
#include <libwps/WPSDocument.h>
bool loadWPSFile(const std::string &filePath) {
    // 初始化解析器
    librevenge::RVNGFileStream input(filePath.c_str());
    if (!input.isStructured()) {
        std::cerr << "Error: Not a valid WPS file" << std::endl;
        return false;
    }

    // 创建文档处理器
    librevenge::RVNGStringVector pages;
    librevenge::RVNGTextDrawingGenerator generator(pages);
    libwps::WPSKind kind = libwps::WPS_TEXT;
    libwps::WPSCreator creator;

    // 执行解析

    libwps::WPSResult result = libwps::WPSDocument::parse(&input, &generator);
    if (result == libwps::RESULT_OK) {
            std::cout << "Successfully parsed WPS file" << std::endl;
            return true;
    }

}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QString qsFilePath = "E:/QtProject/wpsfile/test.wps";
    loadWPSFile(qsFilePath.toStdString());
    MainWindow w;
    w.show();
    return a.exec();
}
