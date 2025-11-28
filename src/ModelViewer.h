#ifndef MODEL_VIEWER_H
#define MODEL_VIEWER_H

#include <iostream>
#include <string>
#include <onnxruntime_cxx_api.h>

#ifdef _WIN32
#include <locale>
#include <codecvt>
#endif

class ModelViewer {
public:
    ModelViewer(const std::string& model_path);
    ~ModelViewer() = default;

    void PrintModelInfo();
    void PrintInputsInfo();
    void PrintOutputsInfo();
    void PrintNodesInfo();
    void PrintMetadata();

private:
    std::string model_path_;
    Ort::Env env_;
    Ort::Session session_;
    
    void PrintTensorInfo(const std::string& name, const Ort::TypeInfo& type_info);
    std::string GetTensorElementTypeString(ONNXTensorElementDataType type);
};

#endif // MODEL_VIEWER_H