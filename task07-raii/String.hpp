#pragma once

class String{
public:
    String();
    String(const char* str);
    String(const String& other);
    String(String&& other) noexcept;
    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;
    ~String();
    
};