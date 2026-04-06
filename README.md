# Esp32-E-ink-Quote-Display
 <h1>Overview</h1>
 
This project uses an ESP32 Dev Board and a Waveshare 4.2 inch e-ink display to make a desk ornament that will display a new quote every day from a csv file stored on board. The quotes are stored in a csv file, accessed using LittleFS, displayed via the manufacturer's provided library, and then the device enters deep sleep. The position is saved using the prefs.h library, meaning it can lose power and still maintain its position in the file. 

<h1>Hardware Setup</h1>

This project uses the provided examples from Waveshare to drive the display, and as such requires the user to download the ESP32 examples from this link: https://www.waveshare.com/wiki/E-Paper_ESP32_Driver_Board and follow the provided instructions to set up the necessary library to call the functions used to write to the screen. I have attached the provided pinout from the page for the sake of convenience

<img width="1232" height="375" alt="image" src="https://github.com/user-attachments/assets/897f9182-673f-4395-a550-3d98535b5751" />

<h1>Uploading Dataset</h1>

After following the Waveshare provided instructions and the library is properly extracted to the correct location, it is also important to upload the data set to the ESP32, which can be done easily via the PlatformIO VS Code extension using this cli command: pio run --target uploadfs 

<h1>Dataset Information</h1>

The quote dataset was taken from the quotable-io repo, an open source repo which gives access to the quotable api's database. The original data can be found here: https://github.com/quotable-io/data. In an effort to ensure that all the quotes fit nicely in the formatting I have set up, i deleted a few of the longest quotes from the data.csv file. 

<h1>Final Examples</h1>
<img width="1121" height="750" alt="image" src="https://github.com/user-attachments/assets/9e42c522-1700-4a31-98fa-b31ff5f7731e" />

Note: I have not yet 3D printed a case for the display, I am currently working on that. I will share the .stl files when I have them as well as post a picture of the final product. 

<h1>Hardware Links</h1> 
E-Ink Display: https://www.amazon.com/4-2inch-Module-Communicating-Resolution-Controller/dp/B074NR1SW2/ref=sr_1_1?sr=8-1

Esp32: https://www.amazon.com/dp/B0718T232Z
