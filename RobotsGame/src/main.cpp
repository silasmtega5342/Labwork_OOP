#include "app/Application.h"
#include "rendering/FileStyle.h"
#include "logging/SplitFileOutput.h"

int main() {
    Application<FileStyle, SplitFileOutput> application;
    application.run();
    return 0;
}
