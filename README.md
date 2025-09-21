DaBootHelper
What is DaBootHelper?
DaBootHelper is a diagnostics tool that helps you find and manage large or suspicious files on your computer. It's a command-line application that runs on Windows and gives you more control over your system's health.

How to Download
There are two easy ways to get the DaBootHelper app.

Easiest Method (Download the App)
This is the fastest way to get a ready-to-use version of the app.

Go to the latest release page on GitHub: [Link to Releases Page]

Download the file named daboothelper.exe.

Save the file to your computer.

Pro Method (Get the Code)
This method is for developers who want to look at the code or make changes. It requires you to have Git installed on your computer.

Open your Command Prompt.

Run the following command:

git clone [https://github.com/DaExploiter4/DaBootHelper-Project.git](https://github.com/DaExploiter4/DaBootHelper-Project.git)

How to Use the App
DaBootHelper is a command-line application, which means you use it by typing commands.

Open your Command Prompt (or MinGW).

Use the cd command to navigate to the folder where you saved daboothelper.exe. For example:

cd C:\DaBootHelper

You can then run the diagnose command to check a folder. For example, to check your "Documents" folder, run:

daboothelper.exe diagnose "C:\Users\YourUsername\Documents"

(Remember to replace YourUsername with your actual Windows username.)
