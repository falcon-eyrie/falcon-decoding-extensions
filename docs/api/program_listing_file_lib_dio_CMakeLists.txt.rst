
.. _program_listing_file_lib_dio_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_lib_dio_CMakeLists.txt>` (``lib/dio/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   add_library(dio dio.cpp dummydio.cpp)
   target_link_libraries(dio utilities)
