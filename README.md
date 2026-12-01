# hoprik-trash-repo
so now my little projects will be here

[![State-of-the-art Shitcode](https://img.shields.io/static/v1?label=State-of-the-art&message=Shitcode&color=7B5804)](https://github.com/trekhleb/state-of-the-art-shitcode)
Говнокодил сам, без ии. Код плох.

Дезассмелер с возможностью эмуляции выполнения кодаа

# Флаги:
1. ASM_DECODER - показывает раздекодированные команды
2. ASM_HEX_LOG - показывает что пришел за код
3. SHOW_BITS - показывает представление в двоичной системе hex
4. SILENT - игнорирует IN и OUT команды при эмуляции


# Таблица кодов смотри последний столбец
Биты работают как система проводов, и через распределение распределются и декодируют так команду, значение берет через битовое умножение
```cpp
 int dst = (num & 0b00001100) >> 2;
 int src =  num & 0b00000011;
```
  <img width="960" height="1280" alt="telegram-cloud-photo-size-2-5217872905566364778-y" src="https://github.com/user-attachments/assets/9692624b-d552-4ff6-bfec-e724c1089b46" />

# Потыкать командки:

*   **Вариант 1:** `0xC0 0x04 0x83 0xC1 0xA1 0x07 0x93 0xC4`
*   **Вариант 2:** `0xC0 0x0A 0x93 0x02 0xB3 0xC1 0x03 0xA7 0x81 0xC4`
*   **Вариант 3:** `0xC0 0xC1 0xA1 0xC2 0x82 0x06 0xB3 0xC4`
*   **Вариант 4:** `0xC0 0x05 0xA3 0x64 0x9C 0xC1 0xBD 0xC7`
*   **Вариант 5:** `0xC0 0x08 0xA3 0x0C 0x93 0xC1 0xB1 0x09 0x83 0xC4`
*   **Вариант 6:** `0xC0 0x04 0xB3 0xC1 0x03 0x97 0x07 0xA7 0x81 0xC4`
*   **Вариант 7:** `0xC0 0xC1 0x81 0xC2 0x05 0x9B 0xA2 0xC4`
*   **Вариант 8:** `0x40 0xC0 0xBC 0xC1 0x87 0x03 0xA7 0xC5`
*   **Вариант 9:** `0xC0 0xC1 0xA1 0xC2 0x04 0xBB 0x92 0x0F 0x83 0xC4`
*   **Вариант 10:** `0xC0 0x0B 0x83 0x03 0xB3 0xC1 0x91 0x06 0xA3 0xC4`

# Мемас: 
<img width="682" height="758" alt="image" src="https://github.com/user-attachments/assets/92d49f95-ed80-411d-af8b-66ef38a5573e" />
