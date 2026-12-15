#include <iostream>
#include <chrono>
#include <thread>

#include <sgui/Gui.h>
#include <sgui/DefaultFiles.h>
#include <sgui/Resources/Layout.h>
#include <sgui/Resources/IconsFontAwesome7.h>

int main()
{
  /**
   * Resources loading
   */
  // fonts
  auto fontsData = sgui::FontHolder ();
  fontsData.load ("normal", sgui::DefaultFont);
  fontsData.load ("bold",   sgui::DefaultBoldFont);
  // texture and atlas
  auto atlas = sgui::TextureAtlas (sgui::DefaultAtlas);
  auto texture = sf::Texture (sgui::DefaultTexture);
  // texts
  auto texts = sgui::TextContainer ();
  texts.loadFromFile (DemoDir"/english_demo.json", "english");
  texts.loadFromFile (DemoDir"/french_demo.json", "french");
  auto currentTongue = "english";
  texts.setTongue (currentTongue);
  // layout
  auto layout = sgui::Layout ();
  layout.loadFromFile (DemoDir"/layout.json");
  
  /**
   * Window initialization
   */
  auto window = sf::RenderWindow (sf::VideoMode ({1900u, 1000u}), "Smolgui Demo");
  window.setFramerateLimit (60);

  /**
   * Gui initialization
   */
  auto gui = sgui::Gui (fontsData.get ("normal"), texture, atlas, window);

  /**
   * Load gui layout and set data
   */
  auto mainPanel = layout.get <sgui::Panel> ("mainPanel");
  mainPanel.hasMenu = true;
  auto closablePanel = layout.get <sgui::Panel> ("closablePanel");
  closablePanel.position.x = mainPanel.position.x + gui.denormalizeSize (mainPanel.size).x + 10.f;
  auto constrainedPanel = layout.get <sgui::Panel> ("constrainedPanels");
  // data
  bool displayFunction = false;
  bool compactLayout = false;
  auto sliderValue = 0.1f;
  auto inputValue = 0.f;
  auto multiLine = texts.get ("textMultiLine");
  auto oneLine = texts.get ("textOneLine");
  auto vector = sf::Vector2f ();
  auto vector3 = sf::Vector3f ();
  auto directory = std::filesystem::current_path ().string ();
  auto fileSelected = directory;
  auto fileSelected2 = directory;
  // for customisation examples
  std::vector <std::string> widgetsName {
    "button", "title box", "separation", "slider", "item box", "progress bar"
  };
  std::unordered_map <std::string, sgui::Widget> widgetsType {
    {"button", sgui::Widget::Button}, {"title box", sgui::Widget::TitleBox},
    {"separation", sgui::Widget::Separation}, {"slider", sgui::Widget::Slider},
    {"item box", sgui::Widget::ItemBox}, {"progress bar", sgui::Widget::ProgressBar}
  };
  auto choosedWidget = std::string ("");

  /**
   * Main App loop
   */
  auto style = sgui::Style ();
  auto timer = sf::Clock ();
  auto time = sf::Clock ();
  auto timeSinceLastUpdate = sf::Time::Zero;
  const auto timePerFrame = sf::seconds (1.f / 60.f);
  while (window.isOpen ())
  {
    /**
     * Input and logic
     */
    const auto dt = timer.restart ();
    timeSinceLastUpdate += dt;
    while (timeSinceLastUpdate > timePerFrame)
    {
      timeSinceLastUpdate -= timePerFrame;
      while (const std::optional event = window.pollEvent ())
      {
        if (event->is <sf::Event::Closed> ()) {
          window.close ();
        }
        gui.update (window, event);
      }
      gui.setStyle (style);
      gui.updateTimer ();
    }

    /**
     * Gui
     */
    auto constraint = layout.get <sgui::Constraints> ("alignment");
    gui.beginFrame ();
    {
      // Closable panel
      if (gui.beginWindow (closablePanel)) {
        // Open or close
        gui.text ("A window");
        if (gui.button ("Open/Close")) {
          mainPanel.isClosed = !mainPanel.isClosed;
        }
        gui.sameLine ();
        gui.text ("Open or close the general demo window");
        gui.separation ();
        if (gui.button ("Add/remove header")) {
          mainPanel.hasHeader = !mainPanel.hasHeader;
        }
        auto buttonTooltip = sgui::Tooltip { .active = true, .display = [&gui] () {
          auto tooltipPanel = sgui::Panel { .size = { 0.3f, 0.05f }, .hasHeader = false };
          if (gui.beginWindow (tooltipPanel)) {
            gui.text ("Add or remove title button of this window.");
            gui.endWindow ();
          }
        }};
        if (gui.button ("Add/remove closable options", {.tooltip = buttonTooltip})) {
          closablePanel.isClosable = !closablePanel.isClosable;
        }
        gui.text (texts.get ("centeredText"), {.horizontal = sgui::HorizontalAlignment::Center});
        gui.separation ();
        // file browser
        gui.fileBrowser (directory, fileSelected);
        gui.fileBrowser (directory, fileSelected2);
        // set function
        const auto phaseMax = 10.f;
        gui.slider (sliderValue, 0.f, phaseMax, {.description = fmt::format ("Slider from 0 to {}, value is {}", phaseMax, sliderValue)});
        const auto descrProgress = fmt::format ("{} %", sliderValue / phaseMax * 100.f);
        gui.progressBar (sliderValue / phaseMax, {.description = descrProgress});
        // display it
        if (displayFunction) {
          auto func = [time, sliderValue] (float x) {
            const auto t = time.getElapsedTime ().asSeconds ();
            const auto value = std::sin (sliderValue*t + 10.f*x);
            return value;
          };
          gui.setSample (100u);
          gui.setPlotRange ({0, 1}, {-1.1, 1.1});
          gui.plot (func, 2.f);
          gui.forcePlotUpdate ();
        }
        // change checkbox texture
        const auto list = std::vector <std::string> {"title_button", "check_box", "icon_button", "slider_bar", "window", "window_with_cap"};
        const auto checkTexture = gui.comboBox (list, {.defaultItem = "check_box"});
        gui.sameLine ();
        gui.text ("Choose checkbox texture");
        const auto checkOptions = sgui::WidgetOptions {
          .description = "Display a function",
          .aspect = {.image = checkTexture, .slices = sgui::Slices::One}
        };
        gui.checkBox (displayFunction, checkOptions);
        // Change window size
        gui.separation ();
        gui.slider (mainPanel.size.y, 0.05f, 0.7f, {.description = fmt::format ("Slider from 0.05 to 0.7, value is :{} ", mainPanel.size.y)});
        // change button texture
        choosedWidget = gui.comboBox (widgetsName);
        gui.sameLine ();
        gui.text ("Change following button aspect");
        gui.sameLine ();
        gui.fontawesome (ICON_FA_ARROW_TURN_DOWN);
        gui.sameLine ();
        gui.text (":");
        if (widgetsType.contains (choosedWidget)) {
          const auto buttonAspect = sgui::WidgetAspect {
            .widget = widgetsType.at (choosedWidget),
            .slices = sgui::Slices::Three
          };
          if (gui.button ("Save layout", {.aspect = buttonAspect})) {
            layout.saveInFile (compactLayout);
          }
        }
        gui.endWindow ();
      }
      // Main panel
      if (gui.beginWindow (mainPanel)) {
        auto getText = false;
        auto tongue = "";
        // use menu to change tongue
        gui.beginMenu ();
        if (gui.menuItem ("Switch to english")) {
          tongue = "english";
          texts.setTongue (tongue);
        }
        if (gui.menuItem ("Switch to french")) {
          tongue = "french";
          texts.setTongue (tongue);
        }
        if (tongue != currentTongue) {
          currentTongue = tongue;
          getText = true;
        }
        gui.endMenu ();
        if (getText) {
          mainPanel.title = texts.get ("mainWindow");
          closablePanel.title = texts.get ("closableWindow");
          multiLine = texts.get ("textMultiLine");
          oneLine = texts.get ("textOneLine");
        }
        gui.separation ();
        // text and text edit
        auto& fonts = style.fontSize;
        gui.text (fmt::format ("Select font size. Normal font size is {}", fonts.normal));
        gui.slider (fonts.title, 12u, 26u, {.description = fmt::format ("Title font size {}", fonts.title)});
        gui.slider (fonts.subtitle, 10u, 22u, {.description = fmt::format ("Subtitle font size {}", fonts.subtitle)});
        if (gui.icon (ICON_FA_SQUARE_PLUS, {.description = "Increase normal font size"})) {
          fonts.normal = sgui::clamp (8u, 20u, fonts.normal + 1);
        }
        gui.sameLine ();
        if (gui.icon (ICON_FA_SQUARE_MINUS, {.description = "Decrease normal font size"})) {
          fonts.normal = sgui::clamp (8u, 20u, fonts.normal - 1);
        }
        gui.inputText (multiLine, {.boxSize = {256.f, 64.f}}, {.description = texts.get ("textDescription")});
        gui.inputText (oneLine, {}, {.description = texts.get ("textDescription")});
        gui.separation ();
        // input number and color 
        gui.inputNumber  (inputValue,      {.description = "input number with text"});
        gui.inputVector2 (vector,          {.description = "input vector2"});
        gui.inputVector3 (vector3,         {.description = "input vector3"});
        gui.inputColor   (style.fontColor, {.description = "font color"});
        gui.separation ();
        // save layout
        gui.checkBox (compactLayout, {.description = "Compact layout"});
        // top panel
        constraint.vertical = sgui::VerticalAlignment::Top;
        constraint.horizontal = sgui::HorizontalAlignment::None;
       	const auto outSize = constrainedPanel.size;
        constrainedPanel.size = gui.normalizeSize ({210.f, 40.f});
        gui.beginPanel (constrainedPanel, constraint);
        gui.text ("Top panel in group");
        gui.endPanel ();
        constrainedPanel.size = outSize;
        gui.endWindow ();
      }
      // bottom panel
      constraint.vertical = sgui::VerticalAlignment::Bottom;
      gui.beginPanel (constrainedPanel, constraint);
      gui.text ("Bottom panel");
      gui.endPanel ();
      // top panel
      constraint.vertical = sgui::VerticalAlignment::Top;
      gui.beginPanel (constrainedPanel, constraint);
      gui.text ("Top panel");
      gui.endPanel ();
      // left panel
      constraint.vertical = sgui::VerticalAlignment::None;
      constraint.horizontal = sgui::HorizontalAlignment::Left;
      gui.beginPanel (constrainedPanel, constraint);
      gui.text ("Left panel");
      gui.endPanel ();
      // right panel
      constraint.horizontal = sgui::HorizontalAlignment::Right;
      gui.beginPanel (constrainedPanel, constraint);
      gui.text ("Right panel");
      gui.endPanel ();
    }
    gui.endFrame ();

    /**
     * Drawing
     */
    window.clear ();
    window.draw (gui);
    window.display ();
  }
}
