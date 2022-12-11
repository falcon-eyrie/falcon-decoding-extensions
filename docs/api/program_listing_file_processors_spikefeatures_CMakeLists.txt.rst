
.. _program_listing_file_processors_spikefeatures_CMakeLists.txt:

Program Listing for File CMakeLists.txt
=======================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_spikefeatures_CMakeLists.txt>` (``processors/spikefeatures/CMakeLists.txt``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

   
   ADD_LIBRARY(spikefeatures "spikefeatures.cpp" )
   
   find_package(OpenMP)
   if(OpenMP_CXX_FOUND)
       TARGET_LINK_LIBRARIES(spikefeatures  PUBLIC OpenMP::OpenMP_CXX)
   
   else()
       TARGET_LINK_LIBRARIES(spikefeatures)
   endif()
