
.. _program_listing_file_processors_multilikelihoodsource_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_multilikelihoodsource_CMakeLists.txt>` (``processors/multilikelihoodsource/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   find_package(OpenMP REQUIRED)
   ADD_LIBRARY(multilikelihoodsource "multilikelihoodsource.cpp")
   TARGET_LINK_LIBRARIES(multilikelihoodsource PUBLIC compressed_decoder_custom OpenMP::OpenMP_CXX)
