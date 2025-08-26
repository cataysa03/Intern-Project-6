#ifndef PDF_UTILS_H
#define PDF_UTILS_H

#include <string>

// PDF generation utility class for creating documentation
class PDFGenerator {
private:
    std::string output_path;

public:
    PDFGenerator(const std::string& path);
    ~PDFGenerator();
    
    void setOutputPath(const std::string& path);
    std::string getOutputPath() const;
    
    bool generateFromText(const std::string& content, const std::string& title);
    bool generateFromREADME(const std::string& readme_path);
};

#endif // PDF_UTILS_H
