
.. _program_listing_file_processors_onlineencoder_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_onlineencoder_CMakeLists.txt>` (``processors/onlineencoder/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   ADD_LIBRARY(onlineencoder "onlineencoder.cpp")
   target_link_libraries(onlineencoder compressed_decoder_custom)
