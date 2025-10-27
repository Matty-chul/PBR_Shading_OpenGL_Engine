//File for general all-purpose experimentation

#include <sandbox/sandbox.h>

using namespace std;

namespace fs = std::filesystem;


void sandbox::initializeSandbox() {

	fs::path testPath = "assets/shaders/Default.VS.glsl";
	cout << "Path " << testPath << (fs::exists(testPath) ? " exists\n" : " does NOT exist\n");
}

