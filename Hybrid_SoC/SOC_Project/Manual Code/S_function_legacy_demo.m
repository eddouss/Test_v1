 clc;close;clear;
% % legacy_code: Integrate existing C/C++ code by using the Legacy Code Tool
% % create/initialize the S function structure
 def=legacy_code('initialize');
% % define the S function name
 def.SFunctionName='S_funcMeanMaxMin';
% % define the S function specs (inputs and outputs)
% % FIXED: Corrected function specification to match the actual C implementation
 def.OutputFcnSpec='void MeanMaxMin(single u1[], single u2, single u3, single y1[3])';
% % define the source file
 def.SourceFiles={'MeanMaxMin.c'};
% % define the header file
 def.HeaderFiles={'MeanMaxMin.h'};
% % generate the c code for S function
 legacy_code('sfcn_cmex_generate',def)
% % compile s function from c file into a binary
 legacy_code('compile',def)
 legacy_code("sfcn_tlc_generate",def)
 legacy_code('slblock_generate',def)

