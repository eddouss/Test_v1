function flancos = flanks(Buff, percent)


dif_pos = 1 + percent/100;  
dif_neg = 1 - percent/100;

for n = 1:(length(Buff)-1)
    
    if(Buff(n) >= 0)
        if(Buff(n) < Buff(n+1))
            if(Buff(n)*dif_pos < Buff(n+1))
                flancos(n) = 1;
            end
        else
            %si I_ensayo(n) > I_ensayo(n+1)
            if(Buff(n)*dif_neg> Buff(n+1))
                flancos(n) = -1;
            end
        end
    else
        % si I_ensayo(n) < 0
        if(Buff(n) < Buff(n+1))
            if(Buff(n)*dif_neg < Buff(n+1))
                flancos(n) = 1;
            end
        else
            %si I_ensayo(n) > I_ensayo(n+1)
            if(Buff(n)*dif_pos > Buff(n+1))
                flancos(n) = -1;
            end
        end
    end
end

 flancos(n+1) = 0;
 
 flancos = flancos';
 end
                