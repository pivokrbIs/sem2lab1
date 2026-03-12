#include <iostream>
#include <algorithm>
#include <cstring>

class String {
private:
    char* data_;
    size_t size_;

    size_t CalculateLength(const char* str) const {
        size_t length = 0;
        while (str[length] != '\0') {
            ++length;
        }
        return length;
    }

public:
    // Конструктор по умолчанию
    String() : data_(nullptr), size_(0) {
        data_ = new char[1];
        data_[0] = '\0';
    }

    // Конструктор из C-строки
    String(const char* input_data) : data_(nullptr), size_(0) {
        if (input_data == nullptr) {
            data_ = new char[1];
            data_[0] = '\0';
            size_ = 0;
            return;
        }
        size_ = CalculateLength(input_data);
        data_ = new char[size_ + 1];
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = input_data[i];
        }
        data_[size_] = '\0';
    }

    // Конструктор копирования
    String(const String& other) : data_(nullptr), size_(other.size_) {
        data_ = new char[size_ + 1];
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
        data_[size_] = '\0';
    }

    // Конструктор перемещения
    String(String&& other) noexcept : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }

    // Деструктор
    ~String() {
        delete[] data_;
    }

    // Оператор присваивания (копированием)
    String& operator=(const String& other) {
        if (this == &other) {
            return *this;
        }

        delete[] data_;
        size_ = other.size_;
        data_ = new char[size_ + 1];
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
        data_[size_] = '\0';
        return *this;
    }

    // Оператор присваивания (перемещением)
    String& operator=(String&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    // Оператор += (конкатенация)
    String& operator+=(const String& other) {
        size_t new_size = size_ + other.size_;
        char* new_data = new char[new_size + 1];

        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        for (size_t i = 0; i < other.size_; ++i) {
            new_data[size_ + i] = other.data_[i];
        }
        new_data[new_size] = '\0';

        delete[] data_;
        data_ = new_data;
        size_ = new_size;
        return *this;
    }

    // Оператор *= (повторение строки m раз)
    String& operator*=(unsigned int multiplier) {
        if (multiplier == 0) {
            delete[] data_;
            data_ = new char[1];
            data_[0] = '\0';
            size_ = 0;
            return *this;
        }

        size_t new_size = size_ * multiplier;
        char* new_data = new char[new_size + 1];

        for (unsigned int k = 0; k < multiplier; ++k) {
            for (size_t i = 0; i < size_; ++i) {
                new_data[k * size_ + i] = data_[i];
            }
        }
        new_data[new_size] = '\0';

        delete[] data_;
        data_ = new_data;
        size_ = new_size;
        return *this;
    }

    // Оператор сравнения ==
    bool operator==(const String& other) const {
        if (size_ != other.size_) {
            return false;
        }
        for (size_t i = 0; i < size_; ++i) {
            if (data_[i] != other.data_[i]) {
                return false;
            }
        }
        return true;
    }

    // Оператор < (лексикографическое сравнение)
    bool operator<(const String& other) const {
        size_t min_size = std::min(size_, other.size_);
        for (size_t i = 0; i < min_size; ++i) {
            if (data_[i] < other.data_[i]) {
                return true;
            }
            if (data_[i] > other.data_[i]) {
                return false;
            }
        }
        return size_ < other.size_;
    }

    // Поиск подстроки
    size_t Find(const String& substring) const {
        if (substring.size_ > size_) {
            return static_cast<size_t>(-1);
        }

        for (size_t i = 0; i <= size_ - substring.size_; ++i) {
            bool found = true;
            for (size_t j = 0; j < substring.size_; ++j) {
                if (data_[i + j] != substring.data_[j]) {
                    found = false;
                    break;
                }
            }
            if (found) {
                return i;
            }
        }
        return static_cast<size_t>(-1);
    }

    size_t Find(const char* substring) const {
        return Find(String(substring));
    }

    // Замена символов
    void Replace(char old_symbol, char new_symbol) {
        for (size_t i = 0; i < size_; ++i) {
            if (data_[i] == old_symbol) {
                data_[i] = new_symbol;
            }
        }
    }

    // Получить размер строки
    size_t Size() const {
        return size_;
    }

    // Проверка на пустоту
    bool Empty() const {
        return size_ == 0;
    }

    // Оператор [] (константный)
    char operator[](size_t index) const {
        return data_[index];
    }

    // Оператор [] (неконстантный, возвращает ссылку)
    char& operator[](size_t index) {
        return data_[index];
    }

    // Удаление символов справа
    void RTrim(char symbol) {
        size_t count = 0;
        for (size_t i = size_; i > 0; --i) {
            if (data_[i - 1] == symbol) {
                ++count;
            } else {
                break;
            }
        }

        if (count == 0) {
            return;
        }

        size_t new_size = size_ - count;
        char* new_data = new char[new_size + 1];
        for (size_t i = 0; i < new_size; ++i) {
            new_data[i] = data_[i];
        }
        new_data[new_size] = '\0';

        delete[] data_;
        data_ = new_data;
        size_ = new_size;
    }

    // Удаление символов слева
    void LTrim(char symbol) {
        size_t count = 0;
        for (size_t i = 0; i < size_; ++i) {
            if (data_[i] == symbol) {
                ++count;
            } else {
                break;
            }
        }

        if (count == 0) {
            return;
        }

        size_t new_size = size_ - count;
        char* new_data = new char[new_size + 1];
        for (size_t i = 0; i < new_size; ++i) {
            new_data[i] = data_[count + i];
        }
        new_data[new_size] = '\0';

        delete[] data_;
        data_ = new_data;
        size_ = new_size;
    }

    // Обмен строк
    void swap(String& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
    }

    // Дружественная функция для вывода
    friend std::ostream& operator<<(std::ostream& output_stream, const String& str);
};

// Оператор вывода в поток
std::ostream& operator<<(std::ostream& output_stream, const String& str) {
    if (str.data_) {
        output_stream << str.data_;
    }
    return output_stream;
}

// Оператор + (конкатенация)
String operator+(const String& first, const String& second) {
    String result = first;
    result += second;
    return result;
}

// Оператор * (повторение строки)
String operator*(const String& str, unsigned int multiplier) {
    String result = str;
    result *= multiplier;
    return result;
}

// Оператор !=
bool operator!=(const String& first, const String& second) {
    return !(first == second);
}

// Оператор >
bool operator>(const String& first, const String& second) {
    return second < first;
}

int main() {
    String s1;  // конструктор по умолчанию
    std::cout << "Конструктор по умолчанию: \"" << s1 << "\"\n";
    String s2("Hello World");  // конструктор из C-строки
    std::cout << "Конструктор из C-строки: \"" << s2 << "\"\n";
    String s3(s2);  // конструктор копирования
    std::cout << "Конструктор копирования: \"" << s3 << "\"\n";
    String s4(std::move(String("Temporary")));  // конструктор перемещения
    std::cout << "Конструктор перемещения: \"" << s4 << "\"\n\n";
    String s5;
    std::cout << "До присваивания: s5 = \"" << s5 << "\"\n";
    s5 = s2;
    std::cout << "После s5 = s2: s5 = \"" << s5 << "\"\n\n";
    std::cout << "s2 = \"" << s2 << "\"\n";
    std::cout << "s2[0] = " << s2[0] << "\n";
    std::cout << "s2[6] = " << s2[6] << "\n";
    s2[0] = 'h';
    std::cout << "После s2[0] = 'h': \"" << s2 << "\"\n\n";
    String str1("Hello, ");
    String str2("World!");
    String str3 = str1 + str2;
    std::cout << "str1 = \"" << str1 << "\"\n";
    std::cout << "str2 = \"" << str2 << "\"\n";
    std::cout << "str1 + str2 = \"" << str3 << "\"\n\n";
    String str4("C++ ");
    std::cout << "До: str4 = \"" << str4 << "\"\n";
    str4 += str2;
    std::cout << "После str4 += str2: \"" << str4 << "\"\n\n";
    String str5("ABC");
    std::cout << "str5 = \"" << str5 << "\"\n";
    String str6 = str5 * 3;
    std::cout << "str5 * 3 = \"" << str6 << "\"\n\n";
    String str7("123");
    std::cout << "До: str7 = \"" << str7 << "\"\n";
    str7 *= 2;
    std::cout << "После str7 *= 2: \"" << str7 << "\"\n\n";
    String a("apple");
    String b("banana");
    String c("apple");
    std::cout << "a = \"" << a << "\"\n";
    std::cout << "b = \"" << b << "\"\n";
    std::cout << "c = \"" << c << "\"\n\n";
    std::cout << "a == c: " << (a == c ? "true" : "false") << "\n";
    std::cout << "a == b: " << (a == b ? "true" : "false") << "\n";
    std::cout << "a != b: " << (a != b ? "true" : "false") << "\n";
    std::cout << "a < b: " << (a < b ? "true" : "false") << "\n";
    std::cout << "a > b: " << (a > b ? "true" : "false") << "\n";
    String text("some string for searching");
    String search("string");
    std::cout << "Текст: \"" << text << "\"\n";
    std::cout << "Поиск \"" << search << "\": позиция " << text.Find(search) << "\n";
    std::cout << "Поиск \"not found\": позиция " << text.Find("not found") << "\n\n";
    String text2("some string");
    std::cout << "До Replace: \"" << text2 << "\"\n";
    text2.Replace('s', 'S');
    std::cout << "После Replace('s', 'S'): \"" << text2 << "\"\n\n";
    std::cout << "Размер \"" << s2 << "\": " << s2.Size() << " символов\n\n";
    String empty;
    std::cout << "Пустая строка пуста? " << (empty.Empty() ? "да" : "нет") << "\n";
    std::cout << "Строка \"" << s2 << "\" пуста? " << (s2.Empty() ? "да" : "нет") << "\n\n";
    String text3("Hello___");
    std::cout << "До RTrim('_'): \"" << text3 << "\"\n";
    text3.RTrim('_');
    std::cout << "После RTrim('_'): \"" << text3 << "\"\n\n";
    String text4("___Hello");
    std::cout << "До LTrim('_'): \"" << text4 << "\"\n";
    text4.LTrim('_');
    std::cout << "После LTrim('_'): \"" << text4 << "\"\n\n";
    String x("first");
    String y("second");
    std::cout << "До swap: x = \"" << x << "\", y = \"" << y << "\"\n";
    x.swap(y);
    std::cout << "После swap: x = \"" << x << "\", y = \"" << y << "\"\n\n";
    std::cout << "Вывод через оператор <<: " << x << " и " << y << "\n\n";
    String complex = "  Hello   World   ";
    std::cout << "Исходная: \"" << complex << "\"\n";
    complex.LTrim(' ');
    std::cout << "После LTrim(' '): \"" << complex << "\"\n";
    complex.RTrim(' ');
    std::cout << "После RTrim(' '): \"" << complex << "\"\n";
    complex.Replace(' ', '-');
    std::cout << "После Replace(' ', '-'): \"" << complex << "\"\n";String search_str = "Hello";
    size_t pos = complex.Find(search_str);
    if (pos != static_cast<size_t>(-1)) {
        std::cout << "Подстрока \"" << search_str << "\" найдена на позиции " << pos << "\n";
    }
    return 0;
}
