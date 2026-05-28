package cz.muni.fi.pb162.zk1;

/**
 * Interface for retrieving photos from a device.
 *
 * @author Joseph Niecephore Niepce
 */
public interface PhotoDevice {

    /**
     * An iterator that returns stored photos one by one.
     *
     * @author Gang of Four
     */
    interface Iterator {
        /**
         * Calling this method repeatedly, the client code
         * gradually obtains all photos.
         *
         * @return a photo or {@code null}
         */
        Photo getNext();
    }

    /**
     * Creates a new photo and stores it on the device.
     *
     * @return {@code true} if photo has been taken,
     *         {@code false} if there were no space for another photo
     */
    boolean makePhoto();

    /**
     * Returns a new iterator.
     *
     * @return a new iterator.
     */
    Iterator getIterator();
}

