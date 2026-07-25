#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

class DisplayJoy {
  private:
    Adafruit_SH1107* m_display;
    int32_t m_x, m_y, m_w, m_h, m_r;
    int32_t last_x, last_y;

  public:
    DisplayJoy(Adafruit_SH1107 *display, const int16_t x, const int16_t y, const int16_t w, const int16_t h, const int16_t r = 2) {
      m_display = display;
      m_x = x;
      m_y = y;
      m_w = w;
      m_h = h;
      m_r = r;
    }
    void draw() {
      m_display->fillRect(m_x, m_y, m_w, m_h, SH110X_BLACK); 
      m_display->drawRect(m_x, m_y, m_w, m_h, SH110X_WHITE);
      last_x = 0;
      last_y = 0;
      int32_t point_x = m_x + m_w / 2;
      int32_t point_y = m_y + m_h / 2;
      m_display->drawCircle(point_x, point_y, 2, SH110X_WHITE);
    }

    void update(const int32_t &value_x, const int32_t &value_y, const bool &value_b) {
      // remove last circle
      m_display->fillCircle(last_x, last_y, m_r, SH110X_BLACK);
      // draw new circle
      int32_t scaled_x = value_x * (m_w - 2*m_r - 2) / 2 / 32768;
      int32_t scaled_y = value_y * (m_h - 2*m_r - 2) / 2 / 32768;
      int32_t point_x = m_x + m_w / 2 + scaled_x;
      int32_t point_y = m_y + m_h / 2 + scaled_y;
      if(value_b) {
        m_display->fillCircle(point_x, point_y, 2, SH110X_WHITE);
      } else {
        m_display->drawCircle(point_x, point_y, 2, SH110X_WHITE);
      }
      last_x = point_x;
      last_y = point_y;
    }
};

class DisplayAxis {
  private:
    Adafruit_SH1107* m_display;
    int32_t m_x, m_y, m_w, m_h;
    bool m_is_vert;

  public:
    DisplayAxis(Adafruit_SH1107 *display, const int16_t x, const int16_t y, const int16_t w, const int16_t h, bool is_vert = false) {
      m_display = display;
      m_x = x;
      m_y = y;
      m_w = w;
      m_h = h;
      m_is_vert = is_vert;
    }

    void draw() {
      m_display->fillRect(m_x, m_y, m_w, m_h, SH110X_BLACK);
      if(m_is_vert) {
        m_display->fillRect(m_x, m_y + m_h / 2, m_w, 2, SH110X_WHITE);
      } else {
        m_display->fillRect(m_x + m_w / 2, m_y, 2, m_h, SH110X_WHITE);
      } 
    }
    
    void update(const int32_t &value) {
      m_display->fillRect(m_x, m_y, m_w, m_h, SH110X_BLACK);
      if(m_is_vert) {
        int32_t scaled = value * m_h / 2 / 32768;
        int32_t top    = std::min(m_y + m_h / 2 - 1, m_y + m_h / 2 + scaled);
        int32_t bottom = std::max(m_y + m_h / 2 + 1, m_y + m_h / 2 + scaled); 
        m_display->fillRect(m_x, top, m_w, bottom-top, SH110X_WHITE);
      } else {
        int32_t scaled = value * m_w / 2 / 32768;
        int32_t left  = std::min(m_x + m_w / 2 - 1, m_x + m_w / 2 + scaled);
        int32_t right = std::max(m_x + m_w / 2 + 1, m_x + m_w / 2 + scaled); 
        m_display->fillRect(left, m_y, right-left, m_h, SH110X_WHITE);
      }
    }
};

class DisplayJoystick {
  private:
    Adafruit_SH1107* m_display;
    DisplayJoy m_joy1;
  
  public:
    DisplayJoystick(Adafruit_SH1107 *display)
      : m_joy1(display,  1, 17, 62, 62)
    {
      m_display = display;
    }

    void draw() {
      m_display->fillRect(0, 0, 64, 128, SH110X_BLACK);
      m_display->setTextColor(SH110X_WHITE, SH110X_BLACK);
      m_display->setCursor(0,0); m_display->print("Joystick:");
      m_joy1.draw();
      m_display->display();
    }

    void update(const int32_t *a, const bool *b) {
      // Serial.print("a[0] = "); Serial.println(a[0]);
      m_joy1.update(a[0], -a[1], b[0]); 
      m_display->display();
    }
};