#pragma once
#include <utils/String.h>

#include <exception>

namespace utils {
    class GenericException : public std::exception {
        public:
            GenericException();
            GenericException(const String& message);
            GenericException(const char* message, ...);
            virtual ~GenericException();

            const char* what() const noexcept override;

        protected:
            String m_message;
    };

    class InputException : public GenericException {
        public:
            InputException();
            InputException(const String& message);
            InputException(const char* message, ...);
    };

    class InvalidArgumentException : public InputException {
        public:
            InvalidArgumentException();
            InvalidArgumentException(const String& message);
            InvalidArgumentException(const char* message, ...);
    };

    class InvalidActionException : public GenericException {
        public:
            InvalidActionException();
            InvalidActionException(const String& message);
            InvalidActionException(const char* message, ...);
    };

    class RangeException : public GenericException {
        public:
            RangeException();
            RangeException(const String& message);
            RangeException(const char* message, ...);
    };

    class FileException : public GenericException {
        public:
            FileException();
            FileException(const String& message);
            FileException(const char* message, ...);
    };
};