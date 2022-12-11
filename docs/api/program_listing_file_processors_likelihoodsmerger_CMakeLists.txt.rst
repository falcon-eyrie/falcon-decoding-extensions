
.. _program_listing_file_processors_likelihoodsmerger_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_likelihoodsmerger_CMakeLists.txt>` (``processors/likelihoodsmerger/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   ADD_LIBRARY(likelihoodsmerger "likelihoodsmerger.cpp")
   target_link_libraries(likelihoodsmerger compressed_decoder_custom)
