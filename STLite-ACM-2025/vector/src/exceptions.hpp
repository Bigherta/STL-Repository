#ifndef SJTU_EXCEPTIONS_HPP
#define SJTU_EXCEPTIONS_HPP

#include <string>

namespace sjtu {

class exception {
   protected:
    const std::string variant = "Exception";  // Default exception type
    std::string detail = "";

   public:
    exception() = default;
    exception(const exception &ec) : variant(ec.variant), detail(ec.detail) {}
    exception(const char *d) : detail(d) {}

    virtual std::string what() const {
        return variant + ": " + detail;
    }

    virtual ~exception() = default;
};

class index_out_of_bound : public exception {
public:
    index_out_of_bound(const std::string& msg = "Index is out of bounds") {
        detail = msg;
    }
    
    // Override the what() function
    std::string what() const override {
        return "IndexOutOfBound Exception: " + detail;
    }
};

class runtime_error : public exception {
public:
    runtime_error(const char *d) : exception(d) {}

    std::string what() const override {
        return "Runtime Error: " + detail;
    }
};

class invalid_iterator : public exception {
public:
    invalid_iterator(const std::string& msg = "Invalid iterator") {
        detail = msg;
    }
    
    // Override the what() function
    std::string what() const override {
        return "InvalidIterator Exception: " + detail;
    }
};

class container_is_empty : public exception {
public:
    container_is_empty(const std::string& msg = "Container is empty") {
        detail = msg;
    }
    
    // Override the what() function
    std::string what() const override {
        return "ContainerIsEmpty Exception: " + detail;
    }
};

}  // namespace sjtu

#endif
