#include <fstream>
#include <string>
#include <stdexcept>

// 1. LSP
// 2. OCP
// 3. ISP
class Printable
    // 3. ISP: An overly specific interface that includes all methods (for every format) 
    // forces classes to implement methods they do not use. 
    // The solution is either to create a universal print() method or to split the interfaces.
{
public:
    virtual ~Printable() = default;

    //   1. LSP: Contract – every subclass knows how to print in all 3 formats -- see below.
    virtual std::string printAsHTML() const = 0;
    virtual std::string printAsText() const = 0;
    virtual std::string printAsJSON() const = 0;
};

class Data : public Printable 
{
public:
    enum class Format // 2. OCP: The class must be modified (not just extended) when adding new formats.
    {
        kText,
        kHTML,
        kJSON
    };

    Data(std::string data, Format format)
        : data_(std::move(data)), format_(format) {
    }

    std::string printAsHTML() const override
    {
        if (format_ != Format::kHTML) {
            throw std::runtime_error("Invalid format!"); // 1. LSP: an unexpected exception — not anticipated in the base class
        }
        return "<html>" + data_ + "<html/>";
    }
    std::string printAsText() const override
    {
        if (format_ != Format::kText) {
            throw std::runtime_error("Invalid format!");// 1. LSP: an unexpected exception — not anticipated in the base class
        }
        return data_;
    }
    std::string printAsJSON() const override
    {
        if (format_ != Format::kJSON) {
            throw std::runtime_error("Invalid format!");// 1. LSP: an unexpected exception — not anticipated in the base class
        }
        return "{ \"data\": \"" + data_ + "\"}";
    }

private:
    std::string data_;
    Format format_; // 1. LSP: the subclass restricts behavior instead of fulfilling the base contract
};

void saveTo(std::ofstream& file, const Printable& printable, Data::Format format)
{
    switch (format) // 2. OCP: The function must be modified (not just extended) when adding new formats.
    {
    case Data::Format::kText:
        file << printable.printAsText();
        break;
    case Data::Format::kJSON:
        file << printable.printAsJSON();
        break;
    case Data::Format::kHTML:
        file << printable.printAsHTML();
        break;
    }
}
// 2. OCP: New functions have to be added here for every new format 
void saveToAsHTML(std::ofstream& file, const Printable& printable) { 
    saveTo(file, printable, Data::Format::kHTML);
}

void saveToAsJSON(std::ofstream& file, const Printable& printable) {
    saveTo(file, printable, Data::Format::kJSON);
}

void saveToAsText(std::ofstream& file, const Printable& printable) {
    saveTo(file, printable, Data::Format::kText);
}