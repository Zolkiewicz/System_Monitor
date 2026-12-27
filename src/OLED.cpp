#include "OLED.hpp"

OLED::OLED(I2cDevice &device) : m_device(device) {}

bool OLED::init()
{
    bool state = true;
    state &= sendCommand(0xAE); //wyłącz panel OLED
    state &= sendCommand(0x00); //adres koluny LOW
    state &= sendCommand(0x10); //adres koluny HIGH
    state &= sendCommand(0x40); //adres startu linii
    state &= sendCommand(0x20); //tryb adresowania strony
    state &= sendCommand(0x00);
    state &= sendCommand(0x81); //ustaw kontrast
    state &= sendCommand(0xCF);
    state &= sendCommand(0xA1); //ustaw remapowanie
    state &= sendCommand(0xC0); //kierunek skanowania
    state &= sendCommand(0xA6); //wyświetlanie bez inwersji
    state &= sendCommand(0xA8); //ustaw multiplex ratio
    state &= sendCommand(0x3F); //1/64
    state &= sendCommand(0xD3); //ustaw display offset
    state &= sendCommand(0x00); //bez offsetu
    state &= sendCommand(0xD5); //ustaw divide ratio/częstotliwość oscylatora
    state &= sendCommand(0x80); //100ramek/sec
    state &= sendCommand(0xD9); //ustaw okres pre charge
    state &= sendCommand(0xF1); //pre charge 15 cykli, discharge 1cykl
    state &= sendCommand(0xDA); //konfiguracja wyprowadzeństerownika
    state &= sendCommand(0x12);
    state &= sendCommand(0xDB); //ustawienie vcomh
    state &= sendCommand(0x40);
    state &= sendCommand(0x8D); //ustawienie Charge Pump
    state &= sendCommand(0x14);
    state &= sendCommand(0xA4); //”podłączenie” zawartości RAM do panelu OLED
    state &= sendCommand(0xA6); //wyłączenie inwersji wyświetlania
    state &= sendCommand(0xAF); //włącza wyświetlacz
    update();

    return state;
}

bool OLED::sendCommand(uint8_t cmd)
{
    return m_device.writeBytes({0x00, cmd});
}

void OLED::clear()
{
}

void OLED::update()
{
}
