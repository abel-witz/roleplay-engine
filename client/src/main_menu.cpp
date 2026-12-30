#include "main_menu.h"

MainMenu::MainMenu(Rml::Context* context) {
    this->context = context;

    // Set up data bindings to synchronize application data.
    if (Rml::DataModelConstructor constructor = this->context->CreateDataModel("animals"))
    {
        constructor.Bind("show_text", &my_data.show_text);
        constructor.Bind("animal", &my_data.animal);
    }

    document = this->context->LoadDocument("./assets/demo.rml");
    if (document)
        document->Show();

    // Replace and style some text in the loaded document.
    Rml::Element *element = document->GetElementById("world");
    element->SetInnerRML(reinterpret_cast<const char *>(u8"🌍"));
    element->SetProperty("font-size", "1.5em");
}

MainMenu::~MainMenu() {
    document->Close();
}