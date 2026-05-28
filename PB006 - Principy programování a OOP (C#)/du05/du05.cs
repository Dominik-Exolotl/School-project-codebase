using System;
using System.Collections;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using KVPair = System.Collections.Generic.KeyValuePair<int, string>;

namespace pb006
{

    interface IIntMap<T>
    {
        int Size();

        T GetValue(int key);

        void Insert(int key, T val);
    }

    class StringListMap : IIntMap<string>
    {
        private List<KVPair> map;
        public StringListMap(IEnumerable<KVPair> keyvals){
            map = new List<KVPair>();
            foreach (KVPair pair in keyvals){
                map.Add(pair);
            }
        }
        public StringListMap(){
            map = new List<KVPair>();
        }

        public int Size(){
            return map.Count;
        }

        public string GetValue(int key){
            foreach (KVPair pair in map){
                if (pair.Key == key){
                    return pair.Value;
                }
            }
            return null;
        }

        public void Insert(int key, string val){
            map.Add(new KVPair (key, val));
        }

        public List<KVPair> GetData(){
            return map;
        }

        public override string ToString(){
            string retval = "[";
            for (int i = 0; i < map.Count; i++){
                retval += map[i].Key.ToString() + " -> \"" + map[i].Value + (i >= map.Count - 1 ? "\"" : "\", ");
            }
            retval += "]";
            return retval;
        }

        public override bool Equals(object obj)
        {
            if (!(obj is StringListMap)){
                return false;
            }
            StringListMap otherMap = (StringListMap) obj;
            if (otherMap.GetData().Count != map.Count){
                return false;
            } 
            foreach (KVPair pair in map){
                if (!(otherMap.GetValue(pair.Key) == pair.Value)){
                    return false;
                }
            }
            return true;
        }

        public override int GetHashCode()
        {
            int hashCode = 0;
            foreach (KVPair pair in map){
                hashCode ^= pair.GetHashCode();
            }
            return hashCode;
        }

    }

    interface IIntervalMap<T>: IIntMap<T>
    {
        int GetStart();
        int GetEnd();
    }

    class ArrayMap<T> : IIntervalMap<T>, IEquatable<ArrayMap<T>>
    {
        private T[] map;
        private int mapStart;
        private int mapEnd;
        public ArrayMap(int start, int end, T initValue = default(T))
        {
            map = new T[end - start + 1];
            for (int i = 0; i < end - start + 1; i++){
                map[i] = initValue;
            }
            mapStart = start;
            mapEnd = end;
        }

        public int Size(){
            return map.Length;
        }

        public T GetValue(int key){
            return (mapStart <= key && key <= mapEnd) ? map[key - mapStart] : default(T); 
        }

        public void Insert(int key, T val){
            if (mapStart <= key && key <= mapEnd){
                map[key - mapStart] = val;
            } 
        }

        public int GetStart(){
            return mapStart;
        }

        public int GetEnd(){
            return mapEnd;
        }

        public T[] GetData(){
            return map;
        }

        public override string ToString(){
            string retval = "[";
            for (int i = 0; i < map.Length; i++){
                retval += (i + mapStart).ToString() + " -> " + map[i] + (i >= map.Length - 1 ? "" : ", ");
            }
            retval += "]";
            return retval;
        }

        public override bool Equals(object obj)
        {
            if (!(obj is ArrayMap<T>)) 
            {
                return false;
            }
            ArrayMap<T> otherMap = (ArrayMap<T>) obj;
            return Equals(otherMap);
        }
        
        public bool Equals(ArrayMap<T> otherMap)
        {
            if (otherMap.GetStart() != mapStart || otherMap.GetEnd() != mapEnd){
                return false;
            }
            for (int i = 0; i < map.Length; i++){
                if (!map[i].Equals(otherMap.GetValue(i + mapStart))){
                    return false;
                }
            }
            return true;
        }
        public override int GetHashCode()
        {
            int hashCode = 0;
            for (int i = 0; i < map.Length; i++){
                // failed on intervals -2:2
                hashCode = hashCode ^ (i - mapStart).GetHashCode() ^ map[i].GetHashCode();
            }
            return hashCode;
        }
    }


    class Program
    {
        static void Main(string[] args)
        {
            // using KVPair = KeyValuePair<int, string>;
            KVPair[] init = new KVPair[] {new KVPair(1, "a"), new KVPair(5, "e"), new KVPair(3, "c")};
            StringListMap listM = new StringListMap(init);
            Console.WriteLine(listM.GetValue(1)); // ~>* "a"
            Console.WriteLine(listM.GetValue(2)); // ~>* null
            listM.Insert(2, "b");
            Console.WriteLine(listM); // ~>* [1 -> "a", 5 -> "e", 3 -> "c", 2 -> "b"]
            Console.WriteLine(listM.Size()); // ~>* 4
            Console.WriteLine(listM.GetData());
            KVPair[] init2 = new KVPair[] {new KVPair(1, "a"), new KVPair(2, "b"), new KVPair(3, "c")};StringListMap listM2 = new StringListMap(init2);
            StringListMap listM3 = new StringListMap();
            listM3.Insert(3, "c");
            listM3.Insert(2, "b");
            Console.WriteLine(listM2.Equals(listM3)); // ~>* False
            listM3.Insert(1, "a");
            Console.WriteLine(listM2.Equals(listM3)); // ~>* True
            // write a longer Equals test
            Console.WriteLine(listM2);
            Console.WriteLine(listM3);
            listM3.Insert(4, "d");
            listM3.Insert(5, "f");
            listM3.Insert(6, "e");
            listM3.Insert(7, "g");
            listM3.Insert(8, "h");
            listM3.Insert(9, "i");
            listM3.Insert(16, "k");
            listM3.Insert(11, "l");
            listM3.Insert(14, "m");
            listM3.Insert(12, "n");
            listM3.Insert(13, "o");
            listM3.Insert(15, "p");
            listM3.Insert(20, "j");
            listM2.Insert(4, "d");
            listM2.Insert(5, "f");
            listM2.Insert(6, "e");
            listM2.Insert(7, "g");
            listM2.Insert(8, "h");
            listM2.Insert(9, "i");
            listM2.Insert(20, "j");
            listM2.Insert(16, "k");
            listM2.Insert(11, "l");
            listM2.Insert(14, "m");
            listM2.Insert(12, "n");
            listM2.Insert(13, "o");
            listM2.Insert(15, "p");
            Console.WriteLine(listM2);
            Console.WriteLine(listM3);
            Console.WriteLine(listM2.Equals(listM3)); // ~>* False
            
            ArrayMap<int> arrayM = new ArrayMap<int>(10, 12);
            Console.WriteLine(arrayM); // ~>* [10 -> 0, 11 -> 0, 12 -> 0]
            Console.WriteLine(arrayM.GetData()); // ~>* [0, 0, 0]
            Console.WriteLine(arrayM.Size()); // ~>* 3
            arrayM.Insert(10, 1);
            arrayM.Insert(11, 2);
            Console.WriteLine(arrayM); // ~>* [10 -> 1, 11 -> 2, 12 -> 0]
            Console.WriteLine(arrayM.Size()); // ~>* 3
            Console.WriteLine(arrayM.GetValue(11)); // ~>* 2
            Console.WriteLine(arrayM.GetValue(42)); // ~>* 0
            Console.WriteLine(arrayM.GetValue(1)); // ~>* 0
            arrayM.Insert(1, 42);
            Console.WriteLine(arrayM); // ~>* [10 -> 1, 11 -> 2, 12 -> 0]
            ArrayMap<int> arrayM2 = new ArrayMap<int>(15, 19, 2);
            Console.WriteLine(arrayM2); // ~>* [15 -> 2, 16 -> 2, 17 -> 2, 18 -> 2, 19 -> 2]
            ArrayMap<int> arrayM3 = new ArrayMap<int>(15, 19, 2);
            Console.WriteLine(arrayM2.Equals(arrayM3)); // ~>* True
            Console.WriteLine(arrayM2.GetHashCode() == arrayM3.GetHashCode()); // ~>* True
            arrayM3.Insert(17,1);
            Console.WriteLine(arrayM2.Equals(arrayM3)); // ~>* False
            Console.WriteLine(arrayM2.GetHashCode() == arrayM3.GetHashCode()); // ~>* False
            ArrayMap<int> arrayM4 = new ArrayMap<int>(15, 20, 2);
            Console.WriteLine(arrayM2.Equals(arrayM4)); // ~>* False
            Console.WriteLine(arrayM4.Equals(arrayM2)); // ~>* False
            ArrayMap<int> toHash1 = new ArrayMap<int>(-2, 2, 1);
            ArrayMap<int> toHash2 = new ArrayMap<int>(-2, 2, 1);
            toHash2.Insert(2, 2);
            Console.WriteLine(toHash1.Equals(toHash2)); // ~>* False
            Console.WriteLine(toHash1.GetHashCode());
            Console.WriteLine(toHash2.GetHashCode());
        }
        // check the evaluation examples
    }
}
