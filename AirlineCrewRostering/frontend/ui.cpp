#include "frontend/ui.h"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <fstream>
#include <sstream>
#include "core/Graph.h"

using namespace ftxui;

#include "frontend/ui.h"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <string>

using namespace ftxui;

void printLine() {
    std::cout << "--------------------------------------------\n";
}

std::string FilePicker() {
    ScreenInteractive screen = ScreenInteractive::TerminalOutput();

    // ---------------- STATE ----------------
    std::string json_path = "data/test1.json";
    bool loaded = false;

    // ---------------- COMPONENTS ----------------
    auto input = Input(&json_path, "JSON file path");

    auto load_button = Button("Load JSON", [&] {
        loaded = true;         // JSON seçildi
        screen.Exit();         // UI’dan çık
    });

    // ---------------- CONTAINER ----------------
    auto container = Container::Vertical({
        input,
        load_button
    });

    // ---------------- RENDERER ----------------
    auto renderer = Renderer(container, [&] {
        return vbox({
            text("✈ Airline Crew Rostering - JSON Path Picker") | bold | center,
            separator(),
            text("Enter JSON file path:"),
            input->Render(),
            load_button->Render() | center
        }) | border;
    });

    // ---------------- LOOP ----------------
    screen.Loop(renderer);

    // ---------------- RETURN ----------------
    if (loaded)
        return json_path;  // seçilen JSON path’i
    return "";             // hiçbir şey seçilmediyse boş string
}


void RunUI() {
    std::string json_path = FilePicker();

    Graph graph(json_path);

    Elements lines;

    // Crew sayısını yaz
    lines.push_back(
        text("Crew count: " + std::to_string(graph.crew.getLength())) | bold
    );
    lines.push_back(separator());

    // Eğer crew yoksa bunu net görelim
    if (graph.crew.getLength() == 0) {
        lines.push_back(text("NO CREW FOUND ❌"));
    }

    // Her crew için path bas
    for (int i = 0; i < graph.crew.getLength(); i++) {
        Crew* c = graph.crew.retrieve(i);

        graph.wrapperPath(c);

        std::string path;
        for (int j = 0; j < c->Path.getLength(); j++) {
            path += c->Path.retrieve(j);
            if (j + 1 < c->Path.getLength())
                path += " -> ";
        }

        lines.push_back(
            text("Crew " + c->id + ": " + path)
        );
    }

    // Render
    auto document = vbox(lines);
    Screen screen = Screen::Create(Dimension::Fit(document));
    Render(screen, document);
    screen.Print();
}