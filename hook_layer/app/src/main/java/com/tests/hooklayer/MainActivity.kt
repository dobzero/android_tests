package com.tests.hooklayer

import android.content.Context
import androidx.appcompat.app.AppCompatActivity
import android.os.Bundle
import com.tests.hooklayer.databinding.ActivityMainBinding

class MainActivity : AppCompatActivity() {

    private lateinit var binding: ActivityMainBinding

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        onCreateMainActivity(applicationContext)

        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)

        // Example of a call to a native method
        binding.sampleText.text = stringFromJNI()
    }

    /**
     * A native method that is implemented by the 'hooklayer' native library,
     * which is packaged with this application.
     */
    external fun stringFromJNI(): String
    external fun onCreateMainActivity(context: Context)

    companion object {
        // Used to load the 'hooklayer' library on application startup.
        init {
            System.loadLibrary("fib_native")

            System.loadLibrary("hook_installer")
        }
    }
}