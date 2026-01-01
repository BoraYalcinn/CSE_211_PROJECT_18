#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include "core/Validation.h"
#include <fstream>
#include <iostream>

using namespace ftxui;

int main() {
    // JSON dosyasını yükle
    std::string jsonPath = "C:/Users/boray/CLionProjects/CSE_211_PROJECT_18/AirlineCrewRostering/data/input_default.json";
    std::ifstream file(jsonPath);
    if (!file.is_open()) {
        std::cerr << "Could not open JSON file!\n";
        return 1;
    }

    Validation val(jsonPath);

    // UI için içerik oluşturalım
    std::vector<Element> rows;

    rows.push_back(text("Crew List:") | bold);

    for (int i = 0; i < val.crew.getLength(); i++) {
        Crew* c = val.crew.retrieve(i);
        std::string info =
            "ID: " + c->id +
            " | Role: " + c->Role +
            " | Base: " + c->S_Pos;
        rows.push_back(text(info));
    }

    // Bir separator ekleyelim
    rows.push_back(separator());

    rows.push_back(text("Auto Computing Best Path...") | color(Color::Green));

    // Best path sonuçlarını göster
    for (int i = 0; i < val.crew.getLength(); i++) {
        Crew* c = val.crew.retrieve(i);
        val.wrapperPath(c);

        std::string pathText = "Crew " + c->id + " Path: ";
        for (int j = 0; j < c->Path.getLength(); ++j) {
            pathText += c->Path.retrieve(j);
            if (j + 1 < c->Path.getLength()) pathText += " -> ";
        }

        rows.push_back(text(pathText));
    }

    // UI layout
    auto document = vbox(std::move(rows));

    auto screen = Screen::Create(Dimension::Full(), Dimension::Fit(document));

    Render(screen, document);
    std::cout << screen.ToString() << std::endl;

    return 0;
}
