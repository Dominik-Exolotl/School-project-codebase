package cz.muni.fi.pb162.zk1;

public class Headphones extends ChargeableDevice{
    
    public Headphones(int minutes){
        super(minutes);
    }

    public Headphones(){
        super(10000);
    }

    @Override
    public String toString(){
        return super.helperToString("Headphones");
    }

}
