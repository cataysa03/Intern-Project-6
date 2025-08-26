#include "pdf_utils.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <podofo/podofo.h>

using namespace PoDoFo;

PDFGenerator::PDFGenerator(const std::string& path) : output_path(path) {}

PDFGenerator::~PDFGenerator() {}

void PDFGenerator::setOutputPath(const std::string& path) {
    output_path = path;
}

std::string PDFGenerator::getOutputPath() const {
    return output_path;
}

bool PDFGenerator::generateFromText(const std::string& content, const std::string& title) {
    try {
        // Create a new PDF document
        PdfMemDocument document;
        
        // Get the page collection and create a new page
        auto& pages = document.GetPages();
        PdfPage& page = pages.CreatePage(PdfPageSize::A4);
        
        // Get the page canvas for drawing
        PdfPainter painter;
        painter.SetCanvas(page);
        
        // Page dimensions
        double pageWidth = page.GetRect().Width;
        double pageHeight = page.GetRect().Height;
        double margin = 80.0;
        double y = pageHeight - margin;
        double lineHeight = 20.0;
        
        // Try multiple font methods to find one that works
        PdfFont* font = nullptr;
        bool fontSuccess = false;
        
        // Method 1: Try standard 14 fonts
        try {
            auto& fontManager = document.GetFonts();
            font = &fontManager.GetStandard14Font(PdfStandard14FontType::Helvetica);
            painter.TextState.SetFont(*font, 12.0);
            fontSuccess = true;
            std::cout << "Using standard Helvetica font" << std::endl;
        } catch (const PdfError& e) {
            std::cout << "Standard font failed: " << e.what() << std::endl;
        }
        
        // Method 2: Try Times font
        if (!fontSuccess) {
            try {
                auto& fontManager = document.GetFonts();
                font = &fontManager.GetStandard14Font(PdfStandard14FontType::TimesRoman);
                painter.TextState.SetFont(*font, 12.0);
                fontSuccess = true;
                std::cout << "Using standard Times font" << std::endl;
            } catch (const PdfError& e) {
                std::cout << "Times font failed: " << e.what() << std::endl;
            }
        }
        
        // Method 3: Try Courier font
        if (!fontSuccess) {
            try {
                auto& fontManager = document.GetFonts();
                font = &fontManager.GetStandard14Font(PdfStandard14FontType::Courier);
                painter.TextState.SetFont(*font, 12.0);
                fontSuccess = true;
                std::cout << "Using standard Courier font" << std::endl;
            } catch (const PdfError& e) {
                std::cout << "Courier font failed: " << e.what() << std::endl;
            }
        }
        
        if (!fontSuccess) {
            throw PdfError(PdfErrorCode::InvalidFontData, __FILE__, __LINE__, "All font methods failed");
        }
        
        // Draw title
        painter.TextObject.Begin();
        painter.TextObject.MoveTo(margin, y);
        painter.TextObject.AddText("Number Guessing Game - Documentation");
        painter.TextObject.End();
        y -= lineHeight * 2;
        
        // Process and display the full content
        std::istringstream contentStream(content);
        std::string line;
        bool inCodeBlock = false;
        
        while (std::getline(contentStream, line)) {
            if (line.empty()) {
                y -= lineHeight * 0.5;
                continue;
            }
            
            // Check if we need a new page
            if (y < margin + lineHeight) {
                painter.FinishDrawing();
                PdfPage& newPage = pages.CreatePage(PdfPageSize::A4);
                painter.SetCanvas(newPage);
                painter.TextState.SetFont(*font, 12.0); // Re-set font for new page
                y = pageHeight - margin;
            }
            
            // Filter out problematic characters and simplify text
            std::string cleanLine = line;
            // Remove or replace problematic characters
            for (char& c : cleanLine) {
                if (c < 32 && c != '\t') c = ' '; // Replace control characters with space
                if (c > 127) c = '?'; // Replace non-ASCII with question mark
            }
            
            // Check if it's a code block marker (starts with ```)
            if (cleanLine.substr(0, 3) == "```") {
                inCodeBlock = !inCodeBlock;
                // Draw code block marker
                painter.TextObject.Begin();
                painter.TextObject.MoveTo(margin + 10, y);
                painter.TextObject.AddText("Code Block");
                painter.TextObject.End();
                y -= lineHeight;
                continue;
            }
            
            // If we're inside a code block, treat all lines as code (including # lines)
            if (inCodeBlock) {
                painter.TextObject.Begin();
                painter.TextObject.MoveTo(margin + 20, y);
                painter.TextObject.AddText(cleanLine);
                painter.TextObject.End();
                y -= lineHeight;
                continue;
            }
            
            // Check if it's a heading (starts with #) - only outside code blocks
            if (cleanLine[0] == '#') {
                // Count the number of # to determine heading level
                int headingLevel = 0;
                while (headingLevel < cleanLine.length() && cleanLine[headingLevel] == '#') {
                    headingLevel++;
                }
                
                // Extract heading text
                std::string headingText = cleanLine.substr(headingLevel);
                // Remove leading spaces
                headingText = headingText.substr(headingText.find_first_not_of(' '));
                
                // Set font size based on heading level
                double fontSize = 16.0 - (headingLevel - 1) * 2.0; // H1=16, H2=14, H3=12, etc.
                if (fontSize < 10.0) fontSize = 10.0;
                
                painter.TextState.SetFont(*font, fontSize); // Re-set font for heading
                
                // Draw heading
                painter.TextObject.Begin();
                painter.TextObject.MoveTo(margin, y);
                painter.TextObject.AddText(headingText);
                painter.TextObject.End();
                y -= lineHeight * 1.5;
                
                // Reset font size for body text
                painter.TextState.SetFont(*font, 12.0); // Re-set font for body text
            }
            // Regular text
            else {
                // Handle long lines by wrapping
                if (cleanLine.length() > 80) {
                    std::string remaining = cleanLine;
                    while (remaining.length() > 80) {
                        size_t spacePos = remaining.rfind(' ', 80);
                        if (spacePos == std::string::npos) spacePos = 80;
                        
                        std::string currentLine = remaining.substr(0, spacePos);
                        painter.TextObject.Begin();
                        painter.TextObject.MoveTo(margin, y);
                        painter.TextObject.AddText(currentLine);
                        painter.TextObject.End();
                        y -= lineHeight;
                        
                        remaining = remaining.substr(spacePos + 1);
                    }
                    if (!remaining.empty()) {
                        painter.TextObject.Begin();
                        painter.TextObject.MoveTo(margin, y);
                        painter.TextObject.AddText(remaining);
                        painter.TextObject.End();
                        y -= lineHeight;
                    }
                } else {
                    painter.TextObject.Begin();
                    painter.TextObject.MoveTo(margin, y);
                    painter.TextObject.AddText(cleanLine);
                    painter.TextObject.End();
                    y -= lineHeight;
                }
            }
        }
        
        // Finish the page
        painter.FinishDrawing();
        
        // Save the document
        document.Save(output_path);
        
        std::cout << "PDF generated successfully: " << output_path << std::endl;
        return true;
        
    } catch (const PdfError& e) {
        std::cerr << "PoDoFo error: " << e.what() << std::endl;
        return false;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return false;
    }
}

bool PDFGenerator::generateFromREADME(const std::string& readme_path) {
    std::ifstream file(readme_path);
    if (!file.is_open()) {
        std::cerr << "Failed to open README file: " << readme_path << std::endl;
        return false;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    std::string content = buffer.str();
    std::string title = "Number Guessing Game - Documentation";
    
    return generateFromText(content, title);
}

// Simple main function for the PDF utility
int main() {
    std::cout << "=== PDF Generator Tool ===" << std::endl;
    std::cout << "Generating PDF from README.md..." << std::endl;
    
    PDFGenerator gen("README_Documentation.pdf");
    if (gen.generateFromREADME("README.md")) {
        std::cout << "Success! PDF generated at: README_Documentation.pdf" << std::endl;
    } else {
        std::cerr << "Failed to generate PDF from README.md" << std::endl;
        return 1;
    }
    
    std::cout << "\nGenerating PDF from custom text..." << std::endl;
    PDFGenerator customGen("Custom_Text.pdf");
    if (customGen.generateFromText("This is a sample text for testing PDF generation.\n\nIt includes multiple lines.\n\nAnd some special characters: #define TEST 123", "Sample Document")) {
        std::cout << "Custom PDF generated successfully!" << std::endl;
    } else {
        std::cerr << "Failed to generate custom PDF" << std::endl;
        return 1;
    }
    
    return 0;
}
