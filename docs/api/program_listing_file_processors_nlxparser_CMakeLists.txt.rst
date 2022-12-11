
.. _program_listing_file_processors_nlxparser_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_nlxparser_CMakeLists.txt>` (``processors/nlxparser/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   
   ADD_LIBRARY(nlxparser "nlxparser.cpp")
   TARGET_LINK_LIBRARIES(nlxparser utilities neuralynx)
