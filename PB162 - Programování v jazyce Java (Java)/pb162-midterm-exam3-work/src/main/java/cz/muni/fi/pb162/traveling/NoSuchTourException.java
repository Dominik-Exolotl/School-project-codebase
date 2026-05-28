package cz.muni.fi.pb162.traveling;

/**
 * The tour does not exist in the system.
 */
public class NoSuchTourException extends TravelAgencyException {

    public NoSuchTourException() {
    }

    public NoSuchTourException(String msg) {
        super(msg);
    }
    
    public NoSuchTourException(Throwable cause) {
        super(cause);
    }
    
    public NoSuchTourException(String msg, Throwable cause) {
        super(msg, cause);
    }    
}
