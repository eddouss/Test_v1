function R0 = Average_R0(I_ensayo,V_ensayo)



i = 1;
R0 = 0;

flancos = flanks(I_ensayo, 50);

for n = 1:(length(I_ensayo))
    
    if (flancos(n) == -1)
        %hay un flanco descendente
        Vmax(i)= V_ensayo(n);
        Vmin(i)= V_ensayo(n+1); 
        Imin(i)= I_ensayo(n+1);
        Imax(i)= I_ensayo(n);
        i=i+1;
    end

end

Vdif = Vmax-Vmin;
Idif = Imax-Imin;

for i = 1: length(Vmax)
   R0 = R0 + Vdif(i)/Idif(i);  
end

R0 = R0/i;

end
