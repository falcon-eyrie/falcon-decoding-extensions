
.. _program_listing_file_processors_eventlogger_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_eventlogger_CMakeLists.txt>` (``processors/eventlogger/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   
   ADD_LIBRARY(eventlogger "eventlogger.cpp")
   TARGET_LINK_LIBRARIES(eventlogger utilities)
