#include <gui/screen1_screen/Screen1View.hpp>
#include <texts/TextKeysAndLanguages.hpp>

extern "C"
{
    extern volatile uint32_t g_sensorPacketCount;

    extern volatile int32_t g_temperature10;
    extern volatile int32_t g_humidity10;
    extern volatile int32_t g_pressure10;

    extern volatile uint16_t g_red;
    extern volatile uint16_t g_green;
    extern volatile uint16_t g_blue;
    extern volatile uint16_t g_clear;
}

Screen1View::Screen1View()
    : x_degeri(0),
      saniye_sayaci(0),
      calisiyor_mu(true)
{
}

Screen1View::~Screen1View()
{
}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();

    Unicode::snprintf(textArea1Buffer, TEXTAREA1_SIZE, "Sicaklik: --");
    Unicode::snprintf(textArea4Buffer, TEXTAREA4_SIZE, "Nem: --");
    Unicode::snprintf(textArea3Buffer, TEXTAREA3_SIZE, "Basinc: --");
    Unicode::snprintf(textArea2Buffer, TEXTAREA2_SIZE, "Renk: --");

    textArea1.invalidate();
    textArea4.invalidate();
    textArea3.invalidate();
    textArea2.invalidate();
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

/* Eski buton artik yok. Link hatasi olmasin diye fonksiyon burada kaliyor. */
void Screen1View::butonBasildi()
{
}

void Screen1View::handleTickEvent()
{
    static uint32_t lastPacketCount = 0U;

    if (g_sensorPacketCount == 0U)
    {
        return;
    }

    /* Sadece yeni UART paketi geldiginde ekrani yenile */
    if (g_sensorPacketCount == lastPacketCount)
    {
        return;
    }

    lastPacketCount = g_sensorPacketCount;

    /* SICAKLIK */
    {
        int value = (int)g_temperature10;
        int absValue = (value < 0) ? -value : value;

        if (value < 0)
        {
            Unicode::snprintf(
                textArea1Buffer,
                TEXTAREA1_SIZE,
                "Sicaklik: -%d.%d",
                absValue / 10,
                absValue % 10
            );
        }
        else
        {
            Unicode::snprintf(
                textArea1Buffer,
                TEXTAREA1_SIZE,
                "Sicaklik: %d.%d",
                absValue / 10,
                absValue % 10
            );
        }
    }

    /* NEM */
    {
        int value = (int)g_humidity10;
        int absValue = (value < 0) ? -value : value;

        Unicode::snprintf(
            textArea4Buffer,
            TEXTAREA4_SIZE,
            "Nem: %d.%d",
            absValue / 10,
            absValue % 10
        );
    }

    /* BASINC */
    {
        int value = (int)g_pressure10;
        int absValue = (value < 0) ? -value : value;

        Unicode::snprintf(
            textArea3Buffer,
            TEXTAREA3_SIZE,
            "Basinc: %d.%d",
            absValue / 10,
            absValue % 10
        );
    }


    /* RENK */
    {
        uint16_t r = g_red;
        uint16_t g = g_green;
        uint16_t b = g_blue;
        uint16_t c = g_clear;

        uint16_t maxValue = r;
        uint16_t minValue = r;

        if (g > maxValue) maxValue = g;
        if (b > maxValue) maxValue = b;

        if (g < minValue) minValue = g;
        if (b < minValue) minValue = b;

        /* Isik cok azsa renk yok */
        if (c < 10 || maxValue == 0)
        {
            Unicode::snprintf(
                textArea2Buffer,
                TEXTAREA2_SIZE,
                "Renk: --"
            );
        }

        /*
         * Kanallar birbirine yakin ise ortam isigi kabul et.
         * En yuksek ile en dusuk arasinda en az %35 fark olmali.
         */
        else if ((maxValue - minValue) * 100U < maxValue * 35U)
        {
            Unicode::snprintf(
                textArea2Buffer,
                TEXTAREA2_SIZE,
                "Renk: --"
            );
        }

        /* KIRMIZI */
        else if ((r > g) && (r > b))
        {
            Unicode::snprintf(
                textArea2Buffer,
                TEXTAREA2_SIZE,
                "Renk: Kirmizi"
            );
        }

        /* YESIL */
        else if ((g > r) && (g > b))
        {
            Unicode::snprintf(
                textArea2Buffer,
                TEXTAREA2_SIZE,
                "Renk: Yesil"
            );
        }

        /* MAVI */
        else if ((b > r) && (b > g))
        {
            Unicode::snprintf(
                textArea2Buffer,
                TEXTAREA2_SIZE,
                "Renk: Mavi"
            );
        }

        else
        {
            Unicode::snprintf(
                textArea2Buffer,
                TEXTAREA2_SIZE,
                "Renk: --"
            );
        }
    }

    textArea1.invalidate();
    textArea4.invalidate();
    textArea3.invalidate();
    textArea2.invalidate();
}

void Screen1View::ekraniGuncelle(int deger)
{
    /* Eski sayaç fonksiyonu artik kullanilmiyor */
}
