
.. _program_listing_file_lib_dsp_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_lib_dsp_CMakeLists.txt>` (``lib/dsp/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   add_library(dsp filter.cpp algorithms.cpp)
   target_link_libraries(dsp yaml-cpp)
