
.. _program_listing_file_processors_eventdelayed_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_eventdelayed_CMakeLists.txt>` (``processors/eventdelayed/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   ADD_LIBRARY(eventdelayed "eventdelayed.cpp")
   TARGET_LINK_LIBRARIES(eventdelayed utilities)
   
   
   if (${TESTING})
       add_executable(eventdelayed_test eventdelayed_test.cpp)
   endif()
