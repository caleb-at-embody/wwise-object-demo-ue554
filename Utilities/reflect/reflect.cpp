#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <regex>
#include <cassert>

struct Field {
    std::string type;
    std::string name;
};

struct StructDef {
    std::string name;
    std::vector<Field> fields;
};

struct EnumValueDef {
    std::string name;
    std::string ue_name;
    std::string explicit_int_value;
};

std::unordered_map<std::string, StructDef> structMap;
std::unordered_map<std::string, std::vector<EnumValueDef>> enumMap; // name to value definitions
std::unordered_map<std::string, std::string> enumMapNameToUeName; // name to UE name

////////////////////////////////////////////////////////////////
std::string trim(const std::string& s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
}

////////////////////////////////////////////////////////////////
std::string stripComment(const std::string& line, std::string& commentItself)
{
    commentItself = "";
  
    size_t pos = line.find("//");
    if (pos != std::string::npos)
    {
        commentItself = line.substr(pos);
    }
  
    return trim(line.substr(0, pos));
}

////////////////////////////////////////////////////////////////
std::string getUeTag(std::string& comment)
{
    size_t pos = comment.find(" UE ");
    if (pos != std::string::npos)
    {
        return comment.substr(pos + 4);
    }
    return "";
}

////////////////////////////////////////////////////////////////
std::vector<std::string> tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::string current;

    for (char ch : input) {
        if (std::isspace(ch)) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        }
        else if (ch == '*') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            tokens.emplace_back("*");
        }
        else {
            current += ch;
        }
    }

    if (!current.empty()) {
        tokens.push_back(current);
    }

    return tokens;
}

////////////////////////////////////////////////////////////////
void parseHeader(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file)
    {
        std::cerr << "Cannot open file.\n";
        exit(1);
    }

    std::string line;
    StructDef currentStruct;
    std::vector<EnumValueDef> currentEnumValues;
    bool inStruct = false;
    bool inEnum = false;

    while (std::getline(file, line))
    {
        std::string comment;
        std::string ue_tag;

        line = stripComment(line, comment);
        ue_tag = getUeTag(comment);

        if (line.empty()) continue;

        if (line.find("typedef struct") == 0) {
            currentStruct = StructDef{};
            inStruct = true;
            continue;
        }

        if (line.find("typedef enum") == 0) {
            currentEnumValues.clear();
            inEnum = true;
            continue;
        }

        if (inStruct) {
            if (line[0] == '}') {
                std::string name = trim(line.substr(1));
                if (!name.empty() && name.back() == ';') name.pop_back();
                currentStruct.name = name;
                structMap[name] = currentStruct;
                inStruct = false;
            }
            else
            {
                auto colon_pos = line.find(";");
                if (colon_pos != std::string::npos)
                {
                    line = line.substr(0, colon_pos);
                }

                auto tokens = tokenize(line);
                if (tokens.size() <= 1)
                {
                    continue;
                }

                auto identifier = tokens[tokens.size() - 1];
                std::string type;
                for (int a = 0; a < tokens.size() - 1; a++)
                {
                    if (type.length())
                    {
                        type = type + " ";
                    }
                    type = type + tokens[a];
                }

                currentStruct.fields.push_back({ type, identifier });
            }
        }
        else if (inEnum) {
            if (line[0] == '}')
            {
                std::string name = trim(line.substr(1));
                if (!name.empty() && name.back() == ';') name.pop_back();
                enumMap[name] = currentEnumValues;
                enumMapNameToUeName[name] = ue_tag; // May be empty, but that's OK, that means that no UE reflection is needed
                inEnum = false;
            }
            else {
                size_t comma = line.find(',');
                if (comma != std::string::npos) line = line.substr(0, comma);
                line = trim(line);
                if (line.compare("{") == 0) {}
                else if (!line.empty())
                {
                    // Remember numeric values
                    std::string explicit_int_value = "";
                    size_t equal = line.find('=');
                    if (equal != std::string::npos)
                    {
                        explicit_int_value = line.substr(equal + 1);
                        explicit_int_value = trim(explicit_int_value);
                        line = line.substr(0, equal);
                    }
                    line = trim(line);
                    if (!ue_tag.length()) ue_tag = line;
                    currentEnumValues.push_back({ line, ue_tag, explicit_int_value });
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////
void generateEnumToStringFuncs(std::ostream& outH, std::ostream& outCpp)
{
    for (const auto& [enumName, values] : enumMap)
    {
        outH << "const char* to_string(" << enumName << " val);\n";
        outCpp << "const char* to_string(" << enumName << " val) {\n";
        outCpp << "    switch(val) {\n";
        for (const auto& v : values) {
            outCpp << "        case " << v.name << ": return \"" << v.name << "\";\n";
        }
        outCpp << "        default: return \"<unknown>\";\n";
        outCpp << "    }\n";
        outCpp << "}\n\n";
    }
    outH << "\n";

    for (const auto& [enumName, values] : enumMap)
    {
        outH << "const wchar_t* to_wstring(" << enumName << " val);\n";
        outCpp << "const wchar_t* to_wstring(" << enumName << " val) {\n";
        outCpp << "    switch(val) {\n";
        for (const auto& v : values) {
            outCpp << "        case " << v.name << ": return L\"" << v.name << "\";\n";
        }
        outCpp << "        default: return L\"<unknown>\";\n";
        outCpp << "    }\n";
        outCpp << "}\n\n";
    }
    outH << "\n";

    /*
    outH << "void UE_LOG_REFLECTED(const FString& Message, ELogVerbosity::Type verbosity);\n";
    outCpp << "void UE_LOG_REFLECTED(const FString& Message, ELogVerbosity::Type verbosity) {\n";
    outCpp << "    switch(verbosity)\n";
    outCpp << "    case ELogVerbosity::Type::Warning:\n";
    outCpp << "        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning, TEXT(\"%s\"), *Message);\n";
    outCpp << "        break;\n";
    outCpp << "    case ELogVerbosity::Type::Error:\n";
    outCpp << "        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Error, TEXT(\"%s\"), *Message);\n";
    outCpp << "        break;\n";
    outCpp << "    default:\n";
    outCpp << "        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT(\"%s\"), *Message);\n";
    outCpp << "        break;\n";
    outCpp << "    }\n;";
    outCpp << "}\n\n;";
    */

    for (const auto& [enumName, values] : enumMap)
    {
        outH << "const ELogVerbosity::Type to_verbosity (const " << enumName << " val);\n";
        outCpp << "const ELogVerbosity::Type to_verbosity (const " << enumName << " val) {\n";
        outCpp << "    switch(val) {\n";
        for (const auto& v : values) {
            outCpp << "        case " << v.name << ": return ";
            if (v.name.find("WARNING") != std::string::npos)
            {
                outCpp << "ELogVerbosity::Type::Warning";
            }
            else if (v.name.find("ERROR") != std::string::npos)
            {
                outCpp << "ELogVerbosity::Type::Error";
            }
            else
            {
                outCpp << "ELogVerbosity::Type::Log";
            }
            // << v.name 
            outCpp << ";\n";
        }
        outCpp << "        default: return ELogVerbosity::Type::Warning;\n";
        outCpp << "    }\n";
        outCpp << "}\n\n";
    }
    outH << "\n";
}

////////////////////////////////////////////////////////////////
void generateStringToEnumFuncs(std::ostream& outH, std::ostream& outCpp)
{
    outH << "// Return true if the string was successfully looked up.\n";
    for (const auto& [enumName, values] : enumMap)
    {
        outH << "bool to_" << enumName << "(const char* strval, " << enumName << "& outval);\n";
        outCpp << "bool to_" << enumName << "(const char* strval, " << enumName << "& outval) {\n";
        for (const auto& v : values) {
            outCpp << "    if (strcmp(strval, \"" << v.name << "\") == 0) { outval = " << v.name << "; return true; }\n";
        }
        outCpp << "    return false;\n";
        outCpp << "}\n\n";
    }
    outH << "\n";
}

////////////////////////////////////////////////////////////////
void generateUnrealEngineEnums(std::ostream& outH, std::ostream& outCpp)
{
    for (const auto& [enumName, values] : enumMap)
    {
        auto ue_name = enumMapNameToUeName[enumName];
        if (ue_name.length() == 0) continue;

        outH << "UENUM(BlueprintType)\n";
        outH << "enum class " << ue_name << " : uint8\n";
        outH << "{\n";

        int max_length = 0;
        for (const auto& v : values) max_length = (v.ue_name.length() > max_length) ? v.ue_name.length() : max_length;
        for (const auto& v : values) {
            outH << "    " << v.ue_name;
            // Alignment
            for (int a = 0; a < max_length - v.ue_name.length() + 1; a++) outH << " ";
            outH << "UMETA(DisplayName = \"" << v.ue_name << "\"),\n";
        }
        outH << "};\n";
        outH << "\n";
    }
}

////////////////////////////////////////////////////////////////
void generateEnumToUeEnumFuncs(std::ostream& outH, std::ostream& outCpp)
{
    for (const auto& [enumName, values] : enumMap)
    {
        auto ue_name = enumMapNameToUeName[enumName];
        if (ue_name.length() == 0) continue;

        outH << ue_name << " to_UE_enum(" << enumName << " val);\n";
        outCpp << ue_name << " to_UE_enum(" << enumName << " val) {;\n";
        outCpp << "    switch(val) {\n";
        for (const auto& v : values) {
            outCpp << "        case " << v.name << ": return " << ue_name << "::" << v.ue_name << ";\n";
        }
        outCpp << "    };\n";
        outCpp << "    return " << ue_name << "::" << values[0].ue_name << ";\n";
        outCpp << "}\n\n";
    }
    outH << "\n";
}

////////////////////////////////////////////////////////////////
void generateSafeToStringFunc(std::ostream& outH, std::ostream& outCpp)
{
    outCpp << "std::wstring uint64_to_hex_wstring(uint64_t value, bool uppercase = true, bool prefix = true, bool leadingZeros = true) {\n";
    outCpp << "    std::wstringstream wss;\n";
    outCpp << "    if (uppercase)\n";
    outCpp << "        wss << std::uppercase;\n";
    outCpp << "    wss << std::hex;\n";
    outCpp << "    wss << value;\n";
    outCpp << "    return wss.str();\n";
    outCpp << "}\n\n";

    outCpp << "std::wstring replace_new_lines(const std::wstring &str) {\n";
    outCpp << "  std::wstring out;\n";
    outCpp << "  for (auto c : str)\n";
    outCpp << "  {\n";
    outCpp << "    if (c == L'\\n') out = out + L\"\\\\n\";\n";
    outCpp << "    else out = out + c;\n";
    outCpp << "  }\n";
    outCpp << "  return out;\n";
    outCpp << "}\n\n";

    outCpp << "std::wstring string_to_wstring(const std::string& str) {\n";
    outCpp << "  std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;\n";
    outCpp << "  return converter.from_bytes(str);\n";
    outCpp << "}\n\n";

    outH << "std::wstring safe_to_wstring(const char* x);\n";
    outCpp << "std::wstring safe_to_wstring(const char* x) {\n";
    // outCpp << "    return uint64_to_hex_wstring((uint64_t)x);\n";
    outCpp << "    if (x == nullptr) return L\"<nullptr>\";\n";
    outCpp << "    if ((uint64_t)x < 0x100000) return uint64_to_hex_wstring((uint64_t)x);\n";
    outCpp << "    return replace_new_lines(string_to_wstring(x));\n";
    outCpp << "}\n\n";

    outH << "std::wstring safe_to_wstring(const ImmerseWideChar* x);\n";
    outCpp << "std::wstring safe_to_wstring(const ImmerseWideChar* x) {\n";
    // outCpp << "    return uint64_to_hex_wstring((uint64_t)x);\n";
    outCpp << "    if (x == nullptr) return L\"<nullptr>\";\n";
    outCpp << "    if ((uint64_t)x < 0x100000) return uint64_to_hex_wstring((uint64_t)x);\n";
    outCpp << "    return replace_new_lines(x);\n";
    outCpp << "}\n\n";
}

////////////////////////////////////////////////////////////////
void generateOutputDataTypes(std::ostream& outH, std::ostream& outCpp)
{
    outH << "struct SINGLE_FIELD\n";
    outH << "{\n";
    outH << "  int id;             // Unique identifier of instances\n";
    outH << "  std::wstring type;   // Name of the type as string\n";
    outH << "  std::wstring name;   // Name of the field as string\n";
    outH << "  std::wstring value;  // Value as string\n";
    outH << "  std::vector<SINGLE_FIELD> nested_values;\n";
    outH << "};\n\n";
}

////////////////////////////////////////////////////////////////
void generatePrintCode2(const std::string& structName              // Type to reflect
                       ,const std::string& varName                 // Variable name of that type
                       ,const std::string& rootVarName             // Root variable name
                       ,std::ostream& outH                         // Generated header file
                       ,std::ostream& outCpp                       // Generated C++ file
                       ,std::vector<std::string>& reported_fields  // Nested fields reported in this call
                       ,std::string& this_instance_name            // Run-time variable name that represents this
                       ,int indent = 0)                            // Current indent
{
    static int counter;
    if (indent == 0) counter = 0;

    if (structMap.count(structName) == 0)
    {
        printf("WARNING: %s is not defined. No output generated for this type.\n", structName.c_str());
        return;
    }

    if (indent == 0)
    {
        std::string reflect_function_prototype = "SINGLE_FIELD reflect_" + std::string(structName) + std::string("(const ") + std::string(structName) + std::string("* ") + std::string(varName) + std::string(")");
        outH << reflect_function_prototype << ";\n";
        outCpp << reflect_function_prototype << "\n{\n";
    }

    assert(structMap.count(structName));
    const auto& s = structMap[structName];
    std::string indentStr(indent * 4 + 4, ' ');
    reported_fields.clear();

    std::string delimiter = ".";
    if (varName.compare(rootVarName) == 0)
    {
        delimiter = "->";
    }

    for (const auto& field : s.fields)
    {
        std::string type = field.type; // parsed
        std::string name = field.name; // parsed

        printf("%s\n", type.c_str());

        bool not_reflected = false;

        // Skipped types
        if (field.type == "const char**")
        {
            not_reflected = true;
        }

        if (field.type.find("* *") != std::string::npos)
        {
            not_reflected = true;
        }

        if (name.substr(0, 1).compare("*") == 0)
        {
            type = type + "*";
            name = name.substr(1);
        }

        char struct_instance[256];
        sprintf_s(struct_instance, 256, "instance%d", counter);
        outCpp << "\n";
        outCpp << indentStr << "SINGLE_FIELD " << struct_instance << ";\n";
        outCpp << indentStr << struct_instance << ".id = " << counter << ";\n";
        outCpp << indentStr << struct_instance << ".type = L\"" << type << "\"" << ";\n";
        outCpp << indentStr << struct_instance << ".name = L\"" << name << "\"" << ";\n";
        reported_fields.push_back(struct_instance);
        counter++;

        if (structMap.count(field.type))
        {
            std::vector<std::string> nested_fields_inside;
            std::string instance_name_inside;

            std::string nested_variable = (varName.compare(rootVarName) == 0) ? varName + "->" + field.name : varName + "." + field.name;
            generatePrintCode2(field.type, nested_variable, rootVarName, outH, outCpp, nested_fields_inside, instance_name_inside, indent + 1);

            bool first_item = true;
            for (auto s : nested_fields_inside)
            {
                if (first_item)
                {
                    outCpp << "\n";
                    first_item = false;
                }
                outCpp << indentStr << struct_instance << ".nested_values.push_back(" << s << ");\n";
            }
        }
        else if (not_reflected)
        {
            outCpp << indentStr << struct_instance << ".value = L\"<not reflected>\";\n";
        }
        else if (enumMap.find(field.type) != enumMap.end())
        {
            outCpp << indentStr << "if (" << rootVarName << " != nullptr) ";
            outCpp << struct_instance << ".value = " << "to_wstring(" << varName << delimiter << field.name << ")" << ";\n";
        }
        else if (field.type == "const char*" || field.type == "char*" || field.type == "char const*")
        {
            outCpp << indentStr << "if (" << rootVarName << " != nullptr) ";
            outCpp << struct_instance << ".value = " << "safe_to_wstring(" << varName << delimiter << field.name << ")" << ";\n";
        }
        else if (field.type == "const ImmerseChar*" || field.type == "const ImmerseChar *")
        {
            outCpp << indentStr << "if (" << rootVarName << " != nullptr) ";
            outCpp << struct_instance << ".value = " << "safe_to_wstring(" << varName << delimiter << field.name << ")" << ";\n";
        }
        else if (field.type == "const ImmerseWideChar*" || field.type == "const ImmerseWideChar *")
        {
            outCpp << indentStr << "if (" << rootVarName << " != nullptr) ";
            outCpp << struct_instance << ".value = " << "safe_to_wstring(" << varName << delimiter << field.name << ")" << ";\n";
        }
        else if (field.type == "bool")
        {
            outCpp << indentStr << "if (" << rootVarName << " != nullptr) ";
            outCpp << struct_instance << ".value = " << "std::wstring(" << varName << delimiter << field.name << " ? L\"true\" : L\"false\")" << ";\n";
        }
        else
        {
            outCpp << indentStr << "if (" << rootVarName << " != nullptr) ";
            outCpp << struct_instance << ".value = " << "std::to_wstring(" << varName << delimiter << field.name << ")" << ";\n";
        }
    }

    if (indent == 0)
    {
        outCpp << "\n";
        outCpp << indentStr << "SINGLE_FIELD " << this_instance_name << ";\n";
        outCpp << indentStr << this_instance_name << ".type = L\"" << structName << "\"" << ";\n";
        outCpp << indentStr << this_instance_name << ".name = L\"" << varName << "\"" << ";\n";
        for (auto s : reported_fields)
        {
            outCpp << indentStr << "the_instance" << ".nested_values.push_back(" << s << ");\n";
        }
        outCpp << indentStr << "return " << this_instance_name << ";\n";
        printf("%d instances reported\n", counter);

        outCpp << "}\n";
    }
}

////////////////////////////////////////////////////////////////
void generatePrintCode(const std::string& structName, const std::string& varName, std::ostream& out, int indent = 4) {
    assert(structMap.count(structName));
    const auto& s = structMap[structName];
    std::string indentStr(indent, ' ');

    for (const auto& field : s.fields) {
        std::string label = indentStr + field.type + " " + field.name;

        if (structMap.count(field.type)) {
            out << indentStr << "result += \"" << label << ":\\n\";\n";
            generatePrintCode(field.type, varName + "." + field.name, out, indent + 4);
        }
        else if (enumMap.count(field.type)) {
            out << indentStr << "result += \"" << label << ": \" + std::string(to_string(" << varName << "." << field.name << ")) + \"\\n\";\n";
        }
        else if (field.type == "const char*" || field.type == "char*" || field.type == "char const*") {
            out << indentStr << "result += \"" << label << ": \" + safe_to_string(" << varName << "." << field.name << ") + \"\\n\";\n";
        }
        else if (field.type == "bool") {
            out << indentStr << "result += \"" << label << ": \" + std::string(" << varName << "." << field.name << " ? \"true\" : \"false\") + \"\\n\";\n";
        }
        else {
            out << indentStr << "result += \"" << label << ": \" + std::to_string(" << varName << "." << field.name << ") + \"\\n\";\n";
        }
    }
}

////////////////////////////////////////////////////////////////
int main(int argc, const char** argv)
{
    if (argc < 5)
    {
        printf("Generate C++ code that creates a string using run-time values of a given structure.\n");
        printf("\n");
        printf("Usage:   reflect -i <header_file_1> <header_file_2> <header_file_3> ... -t <type_to_reflect> <run-time_instance> <output_dir> <output_file>\n");
        printf("\n");
        printf("Example: reflect ImmersePortalTypes.h obj ImmersePortalTypes_reflected SEhmUiParameters\n");
        printf("\n");
        printf("Build: %s\n", __DATE__);
        return 0;
    }

    std::vector<const char*> input_headers;
    const char* type_to_reflect = nullptr;
    const char* runtime_instance = nullptr;
    const char* output_dir = nullptr;
    const char* output_file = nullptr;

    const char** parameters[] = { &type_to_reflect, &runtime_instance, &output_dir, &output_file, nullptr };
    const char*** next_param = parameters;

    int specified = 0;
    bool rest = false;
    for (int a = 1; a < argc; a++)
    {
        if (strcmp(argv[a], "-t") == 0)
        {
            rest = true;
        }
        else
        {
            if (!rest)
            {
                input_headers.push_back(argv[a]);
            }
            else
            {
                **next_param = argv[a];
                specified++;
                next_param++;
                if (*next_param == nullptr) {
                    break;
                }
            }
        }
    }

    if (*next_param != nullptr)
    {
        printf("Not enough parameters provided\n");
        return 0;
    }

    std::string outputHFile = output_dir + std::string("\\Public\\") + output_file + std::string(".h");
    std::string outputHFileRelative = std::string("..\\Public\\") + output_file + std::string(".h");
    std::string outputCppFile = output_dir + std::string("\\Private\\") + output_file + std::string(".cpp");

    for (auto h : input_headers)
    {
        printf("Parsing %s\n", h);
        parseHeader(h);
    }

    std::ofstream outH(outputHFile);
    if (!outH) {
        std::cerr << "Cannot open output file " << outputHFile << "\n";
        return 1;
    }
    std::ofstream outCpp(outputCppFile);
    if (!outCpp) {
        std::cerr << "Cannot open output file " << outputCppFile << "\n";
        return 1;
    }

    std::string structToPrint = type_to_reflect;
    std::string instanceName = runtime_instance;

    outH << "// Autogenerated by reflect.exe\n\n";
    outH << "#pragma once\n\n";
    outH << "#include <string>\n";
    outH << "#include <sstream>\n";
    outH << "#include <vector>\n";
    outH << "#include <stdint.h>\n";
    outH << "#include \"Logging/LogVerbosity.h\"\n\n";
    for (auto h : input_headers)
    {
        outH << "#include \"" << h << "\"\n";
    }
    outH << "\n";

    outCpp << "// Autogenerated by reflect.exe\n\n";
    outCpp << "#include \"" << outputHFileRelative << "\"\n\n";
    outCpp << "#include <locale>\n";
    outCpp << "#include <codecvt>\n";
    outCpp << "#include <string>\n";
    outCpp << "#include <sstream>\n";
    outCpp << "#include <iomanip>\n";
    outCpp << "#include <cstdint>\n";
    outCpp << "\n";

    generateOutputDataTypes(outH, outCpp);
    generateEnumToStringFuncs(outH, outCpp);
    generateStringToEnumFuncs(outH, outCpp);
    generateUnrealEngineEnums(outH, outCpp);
    generateEnumToUeEnumFuncs(outH, outCpp);
    generateSafeToStringFunc(outH, outCpp);

    std::vector<std::string> reported_fields;
    std::string instance_name_inside = "the_instance";
    generatePrintCode2(structToPrint, instanceName, instanceName, outH, outCpp, reported_fields, instance_name_inside);

    std::cout << "Generated code written to: " << outputHFile << "\n";
    std::cout << "Generated code written to: " << outputCppFile << "\n";
    return 0;
}
