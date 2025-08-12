function  TestMIL()

%evalin('base', 'clear out');
%
clc
data1 = readtable('C:\Users\ismail hmairrou\Desktop\SOC_Project\Tests\TestDescription.xlsx', 'Sheet', 1);

Inputs=string(data1.Inputs);
Outpu=string(data1.Outputs);
temp=size(Inputs);
temp3=size(Outpu);
for h=1:temp3(1)
    if ~strcmp(Outpu(h),"")
        Outputs(h)=Outpu(h);
    end

end

temp2=size(Outputs);
NubInp=temp(1);
NubOut=temp2(2);


data = readtable('C:\Users\ismail hmairrou\Desktop\SOC_Project\Tests\TestDescription.xlsx', 'Sheet', 2);
falgDel=data.Delay_use(1);
SearchInp=string(data.InputName);
SearchOut=string(data.OutputName);

Vals=string(data.InputValue);
Vals2=string(data.OutputValue);
NumIn=size(SearchInp);
NumOu=size(SearchOut);
Sivr5=size(data.Var5);
DelD=data.Var5;
delay1=0;
m=0;
for j=1:Sivr5

    if ~isnan(DelD(j))
        m=m+1;
        delay1=[delay1 DelD(j)];
    end
end
delay1=delay1(:,2:m+1);
assignin('base','delay1', delay1);

Sivr5=size(data.Var11);
DelD=data.Var11;
delay2=0;
m=0;
for j=1:Sivr5

    if ~isnan(DelD(j))
        m=m+1;
        delay2=[delay2 DelD(j)];
    end
end
delay2=delay2(:,2:m+1);
assignin('base','delay2', delay2);


for l=1: NubOut
    var1=0;
    r=0;
    for k=1:NumOu
       
        if strcmp(Outputs(l),SearchOut(k))
            r=r+1;
            if falgDel==1
                var1=[var1 ones(1,delay2(r))*eval(Vals2(k))];
            else    
            var1=[var1 ,eval(Vals2(k))];
        end
    end    
   SiVr=size(var1);        
   assignin('base',Outputs(l), var1(:,2:SiVr(2))');
   
end    


for l=1: NubInp
    var=0;
    r=0;
    for k=1:NumIn
        
        if strcmp(Inputs(l),SearchInp(k))
            r=r+1;
            var=[var ones(1,delay1(r))*eval(Vals(k))];

        end
    end    
   SiVr=size(var);   
   assignin('base',Inputs(l), var(:,2:SiVr(2))');
   

end 
sv1=size(var1);
sv=size(var);

CheckCom=sv(2)-sv1(2)

if CheckCom==0
    disp("the two durations are equal")
elseif CheckCom>0
    errordlg("The duration of the test according to the inputs is "+string(sv(2))+"s and it is more than the duration of the test according to the outputs " +string(sv1(2))+"s " + ...
        "" + ...
        "Please add more occurrence of expected outputs or decrease the delays of inputs");
   

else
    errordlg("The duration of the test according to the outputs is "+string(sv(2))+"s and it is more than the duration of the test according to the intputs " +string(sv1(2))+"s " + ...
        "" + ...
        "Please add more occurrence of expected outputs or increase the delays  of inputs");
    
end



Time=0:SiVr(2)-2;
%simIn = Simulink.SimulationInput("Model\Test_Harness\TestHarness");
%simIn = simIn.setModelParameter('StopTime', '200');
%sim(simIn);

end

