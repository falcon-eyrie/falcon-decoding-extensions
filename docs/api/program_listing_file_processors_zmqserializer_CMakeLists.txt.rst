
.. _program_listing_file_processors_zmqserializer_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_zmqserializer_CMakeLists.txt>` (``processors/zmqserializer/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   
   ADD_LIBRARY(zmqserializer "zmqserializer.cpp")
   TARGET_LINK_LIBRARIES(zmqserializer utilities)
