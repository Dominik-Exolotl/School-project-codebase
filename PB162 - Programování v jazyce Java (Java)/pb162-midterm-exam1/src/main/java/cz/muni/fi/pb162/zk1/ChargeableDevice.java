package cz.muni.fi.pb162.zk1;

/**
 * Class for all chargeable devices.
 *
 * @author Dominik Oulehla
 */
public abstract class ChargeableDevice implements Chargeable {
    
    private int minutes;
    private int capacity;

    public ChargeableDevice(int minutes){
        this.minutes = minutes;
        this.capacity = minutes;
    }

    public int getAvailableCapacity(){
        return minutes;
    }

    public void charge(int minutes){
        if (minutes < 0){
            return;
        }
        this.minutes = Math.min(this.minutes + minutes, capacity);
    }

    public boolean use(int minutes){
        if (minutes < 0){
            return true;
        }
        if (minutes > this.minutes){
            this.minutes = 0;
            return false;
        }
        this.minutes -= minutes;
        return true;
    }

    protected String helperToString(String device){
        StringBuilder ans = new StringBuilder();
        ans
            .append(device)
            .append(" has currently ")
            .append(minutes)
            .append(" minutes of electric power");
        return ans.toString();

    }

}
