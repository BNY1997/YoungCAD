#include "YoungCAD/GeometryCore.h"

#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#endif

using youngcad::GeometryDocument;

namespace
{
std::string jsonEscape(const std::string& value)
{
    std::ostringstream result;
    for (unsigned char character : value)
    {
        switch (character)
        {
        case '"': result << "\\\""; break;
        case '\\': result << "\\\\"; break;
        case '\b': result << "\\b"; break;
        case '\f': result << "\\f"; break;
        case '\n': result << "\\n"; break;
        case '\r': result << "\\r"; break;
        case '\t': result << "\\t"; break;
        default:
            if (character < 0x20)
                result << "\\u00" << std::hex << static_cast<int>(character) << std::dec;
            else
                result << character;
        }
    }
    return result.str();
}

std::string stringParam(const std::string& json, const std::string& key)
{
    const std::regex pattern(
        "\"" + key + "\"\\s*:\\s*\"((?:\\\\.|[^\"\\\\])*)\"");
    std::smatch match;
    if (!std::regex_search(json, match, pattern))
        return "";

    std::string value = match[1].str();
    std::string output;
    for (size_t index = 0; index < value.size(); ++index)
    {
        if (value[index] == '\\' && index + 1 < value.size())
        {
            const char escaped = value[++index];
            if (escaped == 'n') output.push_back('\n');
            else if (escaped == 'r') output.push_back('\r');
            else if (escaped == 't') output.push_back('\t');
            else output.push_back(escaped);
        }
        else
        {
            output.push_back(value[index]);
        }
    }
    return output;
}

double numberParam(const std::string& json, const std::string& key,
                   double fallback)
{
    const std::regex pattern(
        "\"" + key + "\"\\s*:\\s*(-?(?:0|[1-9][0-9]*)(?:\\.[0-9]+)?(?:[eE][+-]?[0-9]+)?)");
    std::smatch match;
    if (!std::regex_search(json, match, pattern))
        return fallback;
    return std::stod(match[1].str());
}

std::vector<std::string> objectIds(const std::string& json)
{
    std::vector<std::string> result;
    const std::regex arrayPattern(
        "\"objects\"\\s*:\\s*\\[((?:[^\\]\\[]|\\[[^\\]]*\\])*)\\]");
    std::smatch arrayMatch;
    if (!std::regex_search(json, arrayMatch, arrayPattern))
        return result;

    const std::regex idPattern("\"([^\"]+)\"");
    std::string array = arrayMatch[1].str();
    for (std::sregex_iterator it(array.begin(), array.end(), idPattern),
         end;
         it != end;
         ++it)
        result.push_back((*it)[1].str());
    return result;
}

std::string bboxJson(const youngcad::BoundingBox& bbox)
{
    std::ostringstream json;
    json << "{"
         << "\"min\":["
         << bbox.minX << "," << bbox.minY << "," << bbox.minZ << "],"
         << "\"max\":["
         << bbox.maxX << "," << bbox.maxY << "," << bbox.maxZ << "]"
         << "}";
    return json.str();
}

std::string objectJson(const youngcad::GeometryObject& object)
{
    std::ostringstream json;
    json << "{"
         << "\"id\":\"" << jsonEscape(object.id) << "\","
         << "\"name\":\"" << jsonEscape(object.name) << "\","
         << "\"type\":\"" << jsonEscape(object.type) << "\","
         << "\"valid\":" << (object.valid ? "true" : "false") << ","
         << "\"bbox\":" << bboxJson(object.bounds)
         << "}";
    return json.str();
}

std::string successResponse(const std::string& requestId,
                            std::uint64_t revision,
                            const std::string& result)
{
    std::ostringstream response;
    response << "{\"protocol\":\"youngcad.geometry/1\","
             << "\"request_id\":\"" << jsonEscape(requestId) << "\","
             << "\"revision\":" << revision << ","
             << "\"ok\":true,"
             << "\"result\":" << result << "}";
    return response.str();
}

std::string errorResponse(const std::string& requestId,
                          std::uint64_t revision,
                          const std::string& code,
                          const std::string& message)
{
    std::ostringstream response;
    response << "{\"protocol\":\"youngcad.geometry/1\","
             << "\"request_id\":\"" << jsonEscape(requestId) << "\","
             << "\"revision\":" << revision << ","
             << "\"ok\":false,"
             << "\"error\":{\"code\":\"" << jsonEscape(code)
             << "\",\"message\":\"" << jsonEscape(message) << "\"}}";
    return response.str();
}

std::string processRequest(GeometryDocument& document,
                           const std::string& request)
{
    const std::string requestId = stringParam(request, "request_id");
    const std::string method = stringParam(request, "method");

    if (method == "health")
        return successResponse(requestId, document.revision(),
                               "{\"status\":\"ok\",\"kernel\":\"YoungCADGeometryCore/1\"}");

    if (method == "create_box")
    {
        const std::string name = stringParam(request, "name");
        const double x = numberParam(request, "x", 0.0);
        const double y = numberParam(request, "y", 0.0);
        const double z = numberParam(request, "z", 0.0);
        const double width = numberParam(request, "width", 10.0);
        const double depth = numberParam(request, "depth", 10.0);
        const double height = numberParam(request, "height", 10.0);

        if (width <= 0.0 || depth <= 0.0 || height <= 0.0)
            return errorResponse(requestId, document.revision(),
                                 "INVALID_DIMENSION",
                                 "Box dimensions must be positive");

        const auto change = document.createBox(
            name.empty() ? "Box" : name,
            x, y, z, width, depth, height);
        if (!change.changed)
            return errorResponse(requestId, document.revision(),
                                 "CREATE_FAILED",
                                 "OpenCascade could not create the box");

        youngcad::GeometryObject object;
        document.object(change.objectId, object);
        std::ostringstream result;
        result << "{\"object_id\":\"" << jsonEscape(change.objectId)
               << "\",\"object\":" << objectJson(object) << "}";
        return successResponse(requestId, document.revision(), result.str());
    }

    if (method == "boolean_cut")
    {
        const std::string targetId = stringParam(request, "target_id");
        const std::string toolId = stringParam(request, "tool_id");
        const auto change = document.booleanCut(targetId, toolId);
        if (!change.changed)
            return errorResponse(requestId, document.revision(),
                                 "BOOLEAN_CUT_FAILED",
                                 "Target/tool IDs are invalid or the cut is not valid");

        youngcad::GeometryObject object;
        document.object(change.objectId, object);
        std::ostringstream result;
        result << "{\"object_id\":\"" << jsonEscape(change.objectId)
               << "\",\"object\":" << objectJson(object) << "}";
        return successResponse(requestId, document.revision(), result.str());
    }

    if (method == "list_objects")
    {
        std::ostringstream result;
        result << "{\"objects\":[";
        bool first = true;
        for (const auto& object : document.objects())
        {
            if (!first) result << ",";
            first = false;
            result << objectJson(object);
        }
        result << "]}";
        return successResponse(requestId, document.revision(), result.str());
    }

    if (method == "get_preview")
    {
        const std::string objectId = stringParam(request, "object_id");
        const double deflection = numberParam(request, "deflection", 0.1);
        youngcad::PreviewMesh mesh;
        if (objectId.empty())
            mesh = document.previewAll(deflection);
        else
            mesh = document.preview(objectId, deflection);

        std::ostringstream result;
        result << "{\"positions\":[";
        for (size_t index = 0; index < mesh.positions.size(); ++index)
        {
            if (index != 0) result << ",";
            result << mesh.positions[index];
        }
        result << "],\"indices\":[";
        for (size_t index = 0; index < mesh.indices.size(); ++index)
        {
            if (index != 0) result << ",";
            result << mesh.indices[index];
        }
        result << "],\"revision\":" << document.revision()
               << ",\"object_id\":\"" << jsonEscape(objectId) << "\"}";
        return successResponse(requestId, document.revision(), result.str());
    }

    if (method == "export_model")
    {
        const std::string format = stringParam(request, "format");
        const std::string preset = stringParam(request, "preset");
        const std::string path = stringParam(request, "path");

        if (format != "step_ap242")
            return errorResponse(requestId, document.revision(),
                                 "UNSUPPORTED_FORMAT",
                                 "Only step_ap242 is available in this MVP");
        if (preset != "" && preset != "default")
            return errorResponse(requestId, document.revision(),
                                 "UNSUPPORTED_PRESET",
                                 "The STEP preset is not registered");
        if (path.empty())
            return errorResponse(requestId, document.revision(),
                                 "INVALID_PATH",
                                 "An output path is required");

        const youngcad::ExportResult exportResult =
            document.exportStep(objectIds(request), path);
        if (!exportResult.success)
            return errorResponse(requestId, document.revision(),
                                 "EXPORT_FAILED",
                                 exportResult.error);

        std::ostringstream result;
        result << "{\"format\":\"" << jsonEscape(exportResult.format)
               << "\",\"path\":\"" << jsonEscape(exportResult.path)
               << "\",\"file_size\":" << exportResult.fileSize << "}";
        return successResponse(requestId, document.revision(), result.str());
    }

    return errorResponse(requestId, document.revision(),
                         "UNKNOWN_METHOD",
                         "The geometry kernel method is not registered");
}
}

int main(int argc, char** argv)
{
    GeometryDocument document;
    const bool tcpMode = argc > 1 &&
                         std::string(argv[1]) == "--tcp";

    if (!tcpMode)
    {
        std::string line;
        while (std::getline(std::cin, line))
        {
            if (line.empty())
                continue;
            std::cout << processRequest(document, line) << std::endl;
        }
        return 0;
    }

#ifdef _WIN32
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
        return 1;

    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == INVALID_SOCKET)
    {
        WSACleanup();
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(27182);

    if (bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR ||
        listen(server, SOMAXCONN) == SOCKET_ERROR)
    {
        closesocket(server);
        WSACleanup();
        return 1;
    }

    for (;;)
    {
        SOCKET client = accept(server, nullptr, nullptr);
        if (client == INVALID_SOCKET)
            continue;

        std::string received;
        char buffer[4096];
        for (;;)
        {
            const int count = recv(client, buffer, sizeof(buffer), 0);
            if (count <= 0)
                break;

            received.append(buffer, static_cast<size_t>(count));
            size_t newline = received.find('\n');
            while (newline != std::string::npos)
            {
                const std::string request = received.substr(0, newline);
                received.erase(0, newline + 1);
                const std::string response =
                    processRequest(document, request);
                const std::string framed = response + "\n";
                send(client, framed.c_str(),
                     static_cast<int>(framed.size()), 0);
                shutdown(client, SD_SEND);
                closesocket(client);
                client = INVALID_SOCKET;
                newline = received.find('\n');
            }
            if (client == INVALID_SOCKET)
                break;
        }
        closesocket(client);
    }
#else
    return 1;
#endif
}
