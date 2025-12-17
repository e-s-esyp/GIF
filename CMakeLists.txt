cmake_minimum_required(VERSION 3.16)
project(GIF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Способ A: Используем Magick++-config (самый надежный)
find_program(MAGICKPP_CONFIG Magick++-config)
if(MAGICKPP_CONFIG)
    message(STATUS "Found Magick++-config: ${MAGICKPP_CONFIG}")

    # Получаем флаги компиляции и линковки из Magick++-config
    execute_process(COMMAND ${MAGICKPP_CONFIG} --cppflags
            OUTPUT_VARIABLE MAGICK_CPPFLAGS
            OUTPUT_STRIP_TRAILING_WHITESPACE)

    execute_process(COMMAND ${MAGICKPP_CONFIG} --cxxflags
            OUTPUT_VARIABLE MAGICK_CXXFLAGS
            OUTPUT_STRIP_TRAILING_WHITESPACE)

    execute_process(COMMAND ${MAGICKPP_CONFIG} --ldflags
            OUTPUT_VARIABLE MAGICK_LDFLAGS
            OUTPUT_STRIP_TRAILING_WHITESPACE)

    execute_process(COMMAND ${MAGICKPP_CONFIG} --libs
            OUTPUT_VARIABLE MAGICK_LIBS
            OUTPUT_STRIP_TRAILING_WHITESPACE)

    # Разделяем флаги для корректной обработки
    separate_arguments(MAGICK_CPPFLAGS)
    separate_arguments(MAGICK_CXXFLAGS)
    separate_arguments(MAGICK_LDFLAGS)
    separate_arguments(MAGICK_LIBS)

    # Добавляем исполняемый файл
    add_executable(GIF main.cpp)

    # Применяем флаги компиляции
    target_include_directories(GIF PRIVATE ${MAGICK_CPPFLAGS})
    target_compile_options(GIF PRIVATE ${MAGICK_CXXFLAGS})

    # Применяем флаги линковки
    target_link_options(GIF PRIVATE ${MAGICK_LDFLAGS})
    target_link_libraries(GIF ${MAGICK_LIBS})

else()
    # Способ B: Ручная настройка (если Magick++-config не найден)
    message(WARNING "Magick++-config not found, trying manual configuration...")

    # Ищем основные библиотеки ImageMagick
    find_library(MAGICK++_LIB Magick++ Magick++-6.Q16)
    find_library(MAGICKCORE_LIB MagickCore MagickCore-6.Q16)
    find_library(MAGICKWAND_LIB MagickWand MagickWand-6.Q16)

    # Ищем заголовочные файлы
    find_path(MAGICK_INCLUDE_DIR Magick++.h
            PATHS
            /usr/include/ImageMagick-6
            /usr/include/x86_64-linux-gnu/ImageMagick-6
    )

    if(MAGICK++_LIB AND MAGICKCORE_LIB AND MAGICK_INCLUDE_DIR)
        message(STATUS "Found ImageMagick libraries:")
        message(STATUS "  Magick++: ${MAGICK++_LIB}")
        message(STATUS "  MagickCore: ${MAGICKCORE_LIB}")
        message(STATUS "  MagickWand: ${MAGICKWAND_LIB}")
        message(STATUS "  Include dir: ${MAGICK_INCLUDE_DIR}")

        add_executable(GIF main.cpp)

        # Указываем пути к заголовочным файлам
        target_include_directories(GIF PRIVATE ${MAGICK_INCLUDE_DIR})

        # Ссылаемся на ВСЕ необходимые библиотеки в правильном порядке
        target_link_libraries(GIF ${MAGICK++_LIB} ${MAGICKWAND_LIB} ${MAGICKCORE_LIB})

    else()
        message(FATAL_ERROR "ImageMagick not found. Please install libmagick++-dev")
    endif()
endif()