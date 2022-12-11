
.. _program_listing_file_processors_dummysink_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_dummysink_CMakeLists.txt>` (``processors/dummysink/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   
   add_library(dummysink "dummysink.cpp")
   TARGET_LINK_LIBRARIES(dummysink utilities)
