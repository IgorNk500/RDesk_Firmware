There are some locales for Firmware UI.
You can select locale via `make setlocale_LOCALE` *(ex. `make setlocale_en_US` for US English)*
or use `make setlocale` for use default locale *(en_US)*

---

## Custom locale creation (translation)
### This is a guide on how to create a translation into your language

+ Firstly, run:
```bash
make genlocale_LANGUAGE
```
**Replace `LANGUAGE` with your language and dialect code in lg_DL format**
*(example: en_US for US English)*

> [!WARNING]
>  If your language includes characters other than ASCII,
>  you will need to create your own font for Adafruit GFX

+ Next, look at the hints in the terminal and fill:
+ + Header name in first line
+ + Language name and code in `///// CURRENT LANGUAGE: NOT-STATED (NS) /////` comment

+ Next, fill all locale entries. Use original (`en_US.h`) locale as example

+ Next, set your name and year into `MENU_SHARED_TRANSLATION_COPYRIGHT` entry

+ You can do it all in GitHub fork. Then send pull request for locale adding.\
  **You have a chance to become a contributor!**
