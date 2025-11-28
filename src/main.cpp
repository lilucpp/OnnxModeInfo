#include <iostream>
#include <string>
#include "ModelViewer.h"

void PrintHelp() {
    std::cout << "ONNX Model Viewer - View ONNX Model Information\n";
    std::cout << "Usage: onnx_model_viewer [options] <model_file_path>\n";
    std::cout << "Options:\n";
    std::cout << "  -h, --help\t\tShow help information\n";
    std::cout << "  -i, --info\t\tShow model basic information\n";
    std::cout << "  -n, --nodes\t\tShow model node information\n";
    std::cout << "  -t, --inputs\t\tShow model input information\n";
    std::cout << "  -o, --outputs\t\tShow model output information\n";
    std::cout << "  -m, --metadata\t\tShow model metadata\n";
    std::cout << "\nExamples:\n";
    std::cout << "  onnx_model_viewer -i model.onnx\n";
    std::cout << "  onnx_model_viewer --nodes model.onnx\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        PrintHelp();
        return 1;
    }

    std::string model_path;
    bool show_info = false;
    bool show_nodes = false;
    bool show_inputs = false;
    bool show_outputs = false;
    bool show_metadata = false;

    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            PrintHelp();
            return 0;
        } else if (arg == "-i" || arg == "--info") {
            show_info = true;
        } else if (arg == "-n" || arg == "--nodes") {
            show_nodes = true;
        } else if (arg == "-t" || arg == "--inputs") {
            show_inputs = true;
        } else if (arg == "-o" || arg == "--outputs") {
            show_outputs = true;
        } else if (arg == "-m" || arg == "--metadata") {
            show_metadata = true;
        } else {
            model_path = arg;
        }
    }

    if (model_path.empty()) {
        std::cerr << "Error: Model file path must be provided" << std::endl;
        PrintHelp();
        return 1;
    }

    try {
        ModelViewer viewer(model_path);

        // If no specific option is specified, display all information by default
        if (!show_info && !show_nodes && !show_inputs && !show_outputs && !show_metadata) {
            show_info = true;
            show_inputs = true;
            show_outputs = true;
            show_metadata = true;
        }

        if (show_info) {
            viewer.PrintModelInfo();
        }

        if (show_inputs) {
            viewer.PrintInputsInfo();
        }

        if (show_outputs) {
            viewer.PrintOutputsInfo();
        }

        if (show_nodes) {
            viewer.PrintNodesInfo();
        }
        
        if (show_metadata) {
            viewer.PrintMetadata();
        }
        
    } catch (const Ort::Exception& ex) {
        std::cerr << "ONNX Runtime Error: " << ex.what() << std::endl;
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}